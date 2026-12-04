#pragma once
#include "AEVehicleAudioSettings.h"
class CPed;
struct tVehicleAudioBankSlot {
    short BankID;
    short RefCount;
};
typedef char tVehicleAudioBankSlot_size_check[sizeof(tVehicleAudioBankSlot) == 4 || sizeof(void*) != 4 ? 1 : -1];
extern tVehicleAudioBankSlot gVehicleAudioBankSlots[10];              // 0xbfaf64, slots 7..16
extern short gNextVehicleAudioBankSlot;                               // 0xbfaf5c, round-robin index
extern CPed* gVehicleAudioRadioDriver;                                // 0xbfaf50
extern CPed* gVehicleAudioPlayerDriver;                               // 0xbfaf54
extern char gVehicleAudioHelicoptersDisabled;                         // 0xbfaf58
extern tVehicleAudioSettings* gVehicleAudioSettingsForRadio;          // 0xbfaf60
tVehicleAudioSettings* StaticGetPlayerVehicleAudioSettingsForRadio(); // 0x5008c0
