#pragma once
class CVehicle;
// CCurrentVehicle: the object at 0xc0fee0 (the vehicle the player drives; its name goes to the HUD).
// Name and layout from gta-reversed's CCurrentVehicle (m_pVehicle; Process), correlated by behaviour:
// 0x57ad50 stores the player's vehicle (flag 0x100 in the ped's flags) and pushes the model's name to the HUD.
class CCurrentVehicle {
public:
    void Process();       // 0x57ad50
    CVehicle* m_pVehicle; // +0x0
};
typedef char CCurrentVehicle_size_check[sizeof(CCurrentVehicle) == 4 || sizeof(void*) != 4 ? 1 : -1];
