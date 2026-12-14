#define DIRECTINPUT_VERSION 0x0800
#include "Common.h"
#include "ColourSet_577.h"
#include "ColPoint.h"
#include "Maths.h"
#include "tasks/TaskSimpleClasses.h"
#include "AEAudioPlatform.h"
#include "AEAudioData.h"
#include "DataGlobals.h"
#include "RdataConsts.h"
#include "IkMgr.h"
#include "tasks/TaskComplexClasses.h"
#include <stdio.h>
#include "PedIntelligence.h"
#include "RwCamera.h"
#include "Cam.h"
#include "Sprite2d.h"
#include "IdleCam.h"
#include "PedModelInfo.h"
#include "ColModel.h"
#include "Text.h"
#include "AudioEngine.h"
#include "Task.h"
#include "Pad.h"
#include "CCamAimRecord.h"
#include "KeyboardState.h"
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <new>
#include <windows.h>
#include <dinput.h>
#include "Matrix.h"
#include "Ped.h"
#include "Vehicle.h"
#include "RwGlobals.h"
#include "BaseModelInfo.h"
#include "StaticObjects.h"
#include "Camera.h"
#include "CCamSettings.h"
#include "ControllerCameraDrafts.h"
#include "RecordBuffer.h"
#include "PlayerInfo.h"
#include "Weapon.h"
#include "Clothes.h"
#include "Bike.h"
#include "Automobile.h"
#include "Directory.h"
#include "DirEntry.h"
#include "Wanted.h"
#include "ColSphere.h"
#include "ColData.h"
#include "Garage.h"
#include "CullZone.h"
#include "TaskManager.h"
#include "PlayerPed.h"
#include "ControllerConfig.h"
#include "MouseState.h"
#include "Timer.h"
#include "Zone.h"
#include "InterestingEvents.h"
#include "Im3DVertex.h"
#include "DataGlobalsC.h"
#include "AEAudioGameState.h"
#include "Pools.h"
#include "World.h"
#include "PsGlobal.h"
#include "rw_api.h"
#include "MenuMgr.h"
#include "Vector.h"
#include "HandlingMgr.h"
#include "BugstarInterface.h"
#include "BugstarMessage.h"
#include "VehicleModelInfo.h"
#include "AccidentManager.h"

// Boundary: unproven: game clock and time of day (0x53ae90-0x53b260), named by the clock globals it uses (gClockHours, gClockMinutes, ...); contiguous run between the camera and the controller config.
extern char gCheatActive[0x5c]; // 0x9e0c58
extern unsigned char gStoredGameClockMinutes; // 0xbfd4bd
extern char gStoredGameClockHours;          // 0xbfd4be
extern char gStoredGameClockDays;          // 0xbfd4bf
short g_bfd4c0; // 0xbfd4c0
extern unsigned char gStoredGameClockMonths; // 0xbfd4c2
extern char gClockHasBeenStored;          // 0xbfd4bc
int gClockLastTick; // 0xbfd4cc
int gMsPerGameMinute; // 0xbfd4d0 name: Android CClock::ms_nMillisecondsPerGameMinute
unsigned char gClockMonth; // 0xbfd4c9
unsigned char gClockDay; // 0xbfd4c8
unsigned char gClockHours; // 0xbfd4c7
unsigned char gClockMinutes; // 0xbfd4c6
unsigned short gClockSeconds; // 0xbfd4c4
unsigned char gClockDayOfWeek; // 0xbfd4c3
extern int gClockLastTick;            // 0xbfd4cc
void IncrementStat_572cd0(unsigned short stat, float v); // 0x572cd0
extern unsigned char gClockDayOfWeek; // 0xbfd4c3
extern unsigned char gClockDay; // 0xbfd4c8
extern unsigned char gClockMonth; // 0xbfd4c9

// name: Android CClock::Initialise
// 0x53ae90
char InitialiseClock(int a0) {
    gMsPerGameMinute = a0;
    gClockMonth = 1;
    gClockDay = 1;
    gClockLastTick = gTimeMs;
    gClockHours = 12;
    gClockMinutes = 0;
    gClockSeconds = 0;
    gClockHasBeenStored = 0;
    gClockDayOfWeek = 4;
    return 0;
}

// carries seconds into minutes, hours, days and months
// 0x53aee0
void NormaliseGameClock_53aee0() {
    if (gClockSeconds >= 0x3c) {
        unsigned short q = gClockSeconds / 0x3c;
        unsigned n = q;
        gClockMinutes += (char)n;
        do
            gClockSeconds -= 0x3c;
        while (--n);
    }
    if (gClockMinutes >= 0x3c) {
        unsigned n = (unsigned)gClockMinutes / 0x3c;
        gClockHours += (char)n;
        do
            gClockMinutes -= 0x3c;
        while (--n);
    }
    if (gClockHours >= 0x18) {
        unsigned n = (unsigned)gClockHours / 0x18;
        gClockDay += (char)n;
        do
            gClockHours -= 0x18;
        while (--n);
    }
    if (gClockDay > 0x1f) {
        gClockMonth++;
        gClockDay = 1;
    }
    if (gClockMonth > 0xc)
        gClockMonth = 1;
}

// game minutes from the clock until h:m (wrapping past midnight)
// 0x53afb0
int GetMinutesToTimeOfDay(unsigned char h, unsigned char m) {
    unsigned now = gClockHours * 60 + gClockMinutes;
    unsigned t = h * 60 + m;
    if (t < now)
        t += 1440;
    return t - now;
}

// is the clock hour within [on, off) (wrapping past midnight)
// 0x53aff0
bool GetIsTimeInRange(unsigned char on, unsigned char off) {
    if (on <= off) {
        if (gClockHours >= on && gClockHours < off)
            return true;
    } else if (gClockHours >= on || gClockHours < off) {
        return true;
    }
    return false;
}

// advances the game clock: a minute per 0xbfd4d0 ms (or every frame with 0x9e0c63), carrying into
// hours, days (stat 0x86 += 1), weekday and month; then the seconds from the remainder
// 0x53b020
void Func_53b020() {
    if (((int)(gTimeMs - gClockLastTick) > gMsPerGameMinute || gCheatActive[11]) && !gCheatActive[55] && !gCheatActive[56]) {
        gClockMinutes++;
        gClockLastTick += gMsPerGameMinute;
        if (gCheatActive[11])
            gClockLastTick = gTimeMs;
        if (gClockMinutes >= 60) {
            gClockMinutes = 0;
            gClockHours++;
            if (gClockHours >= 24) {
                gClockDay++;
                gClockHours = 0;
                if (gClockDayOfWeek == 7)
                    gClockDayOfWeek = 1;
                else
                    gClockDayOfWeek++;
                IncrementStat_572cd0(0x86, 1.0f);
                if (gClockDay >= gDaysInMonth[gClockMonth - 1]) {
                    gClockDay = 1;
                    gClockMonth++;
                    if (gClockMonth > 12)
                        gClockMonth = 1;
                }
            }
        }
    }
    gClockSeconds = (unsigned short)((gTimeMs - gClockLastTick) * 60 / (unsigned)gMsPerGameMinute);
}

// 0x53b130
void StoreClock() {
    gStoredGameClockMonths = gClockMonth;
    gStoredGameClockDays = gClockDay;
    gStoredGameClockHours = gClockHours;
    gStoredGameClockMinutes = gClockMinutes;
    g_bfd4c0 = gClockSeconds;
    gClockHasBeenStored = 1;
}

// 0x53b180
void Func_53b180() {
    gClockMonth = gStoredGameClockMonths;
    gClockDay = gStoredGameClockDays;
    gClockHours = gStoredGameClockHours;
    gClockMinutes = gStoredGameClockMinutes;
    gClockSeconds = g_bfd4c0;
}

// 0x53b1c0
void Func_53b1c0(int param_1) {
    if (param_1 != 0) {
        gClockDay = gClockDay + 1;
        if (gClockDay > gDaysInMonth[gClockMonth - 1]) {
            gClockDay = 1;
            gClockMonth = gClockMonth + 1;
            if (0xc < gClockMonth) {
                gClockMonth = 1;
            }
        }
        gClockDayOfWeek = gClockDayOfWeek + 1;
        if (7 < gClockDayOfWeek) {
            gClockDayOfWeek = 1;
            return;
        }
    } else {
        gClockDay = gClockDay - 1;
        if (gClockDay == 0) {
            gClockMonth = gClockMonth - 1;
            if (gClockMonth == 0) {
                gClockMonth = 0xc;
            }
            gClockDay = gDaysInMonth[gClockMonth - 1];
        }
        gClockDayOfWeek = gClockDayOfWeek - 1;
        if (gClockDayOfWeek == 0) {
            gClockDayOfWeek = 7;
        }
    }
    return;
}

// 0x53b260
void SetTimeOfDay(unsigned char hours, unsigned char minutes, char dayOfWeek) {
    gClockLastTick = gTimeMs;
    gClockHours = hours;
    gClockMinutes = minutes;
    if (dayOfWeek) {
        gClockDay++;
        gClockDayOfWeek = dayOfWeek;
    }
    gClockSeconds = 0;
    NormaliseGameClock_53aee0();
}
