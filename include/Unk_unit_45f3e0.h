#pragma once

class CReplayRec_462_Ext {
public:
    void Func_4605f0(int* param_2, int param_3);
    void Func_460650(int* param_2, float param_3);
    void Func_4606d0(int* param_2, int param_3);
    void Func_460730(int* param_2, float param_3);
    void Func_461410(int param_2, float param_3);
};

struct CMatrix_45f {
    float data[18];
    void InitFromCompressed(void* dst);       // 0x5b1c60
    void CopyFrom(const void* src);           // 0x5b2440
    void Add(const void* other);              // 0x5b1250
    void CopyToMatrix(void* dst);             // 0x5b1e10
    void SetUnity();                          // 0x5b12d0
    ~CMatrix_45f();                           // 0x5b1130 (frees the data at +0x40 when +0x44 is set)
};

struct CVector_45f {
    float x, y, z;
    void Normalise();                         // 0x5b3380
};

struct CEntityRef_45f {
    void CleanUpOldReference(void* ref);      // 0x568cf0
    void RegisterReference(void* ref);        // 0x568e60
};

struct CDamageMgr_45f {
    int GetDoorStatus(int door);              // 0x6f5530
    void SetDoorStatus(int door, int status); // 0x6f54c0
};

struct CVehHelper_45f {
    void SetDoorDamage(int door, int a1);     // 0x6dfb70
    void FixBike_6e5920();                    // 0x6e5920
    void* CtorAutomobile(int model, int createdBy, int a2); // 0x6def80
    void* CtorMonsterTruck(int model, int createdBy);       // 0x6fd7a0
    void* CtorQuadBike(int model, int createdBy);           // 0x7032e0
    void* CtorBoat(int model, int createdBy);               // 0x6f3a90
    void* CtorTrain(int model, int createdBy);              // 0x706300
    void* CtorTrailer(int model, int createdBy);            // 0x7054c0
    void* CtorBike(int model, int createdBy);               // 0x6ee0a0
    void* CtorBmx(int model, int createdBy);                // 0x6ee540
    void* CtorHeli(int model, int createdBy);               // 0x6f8a10
    void* CtorPlane(int model, int createdBy);              // 0x6fdb00
    void Audio_5014f0();                      // 0x5014f0
};

struct CPedHelper_45f {
    void* CtorPlayerPed(int a0, int a1);      // 0x62aad0
    void* CtorCivilianPed(int pedType, int model); // 0x5f9b50
    void SetPedState(int state);              // 0x600a80
    void RemoveWeaponModel(int model);        // 0x5ff6a0
    void AddWeaponModel(int model);           // 0x602290
    void UpdatePlayerInfo_6261d0();           // 0x6261d0
    void ClearIntelligence_5626a0();          // 0x5626a0
};

struct CCamHelper_45f {
    void SetFadeColour(int a0, int a1);       // 0x521f00
};

struct CAudioHelper_45f {
    char GetRadioStation();                   // 0x4f38d0
    void StartRadio(int a0, int a1);          // 0x5130f0
    void Func_518690(int a0, int a1, int a2); // 0x518690
    void Func_5172f0(float a0, int a1);       // 0x5172f0
    void Func_517d00();                       // 0x517d00
    void SetEffectsMasterVolume(int a0);                 // 0x512eb0
    void SetMusicMasterVolume(int a0);                 // 0x512e80
    void RetuneRadio_514110(int a0);                 // 0x514110
    void Func_5180a0();                       // 0x5180a0
};
