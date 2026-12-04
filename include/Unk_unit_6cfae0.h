#pragma once
// Helper declarations for rough first drafts in src/Entity/Vehicle/Automobile.cpp.

struct CDamageMgr_6cfae0 {
    void Reset_6f53d0();                                         // 0x6f53d0
    void SetPanelStatus_6f5440(int panel, int status);           // 0x6f5440
    unsigned char GetPanelStatus_6f5470(int panel);              // 0x6f5470
    void SetWheelStatus_6f5490(int wheel, unsigned char status); // 0x6f5490
    int GetWheelStatus_6f54b0(int wheel);                        // 0x6f54b0
    void SetDoorStatus_6f54c0(int door, unsigned char status);   // 0x6f54c0
    int GetDoorStatus_6f5530(int door);                          // 0x6f5530
    void FuckCarCompletely_6f5910(bool skip);                    // 0x6f5910
    static int GetPanelNode_6f59e0(int panel);                   // 0x6f59e0 (cdecl, no this)
    static int GetDoorNode_6f5a40(int door);                     // 0x6f5a40 (cdecl, no this)
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x9];
    unsigned int field_9; // +0x9
    short field_d;        // +0xd
    char pad_f[0x1];
    unsigned int field_10; // +0x10
    unsigned int field_14; // +0x14
};

struct CDoor_6cfae0 {
    void Retract_6f6270(float ratio); // 0x6f6270
};

struct CPanel_6cfae0 {
    void SetPanel_6f6470(int a0, int a1, float a2); // 0x6f6470
};

struct CMatrix_6cfae0 {
    char pad[0x48];
    void Dtor_5b1130();                                      // 0x5b1130
    void CopyToRwMatrix_5b11d0(void* rwMat);                 // 0x5b11d0
    void SetTranslateOnly_5b1390(float x, float y, float z); // 0x5b1390
    void UpdateRW_5b1e00();                                  // 0x5b1e00
    void SetRotateZOnly_5b1f00(float angle);                 // 0x5b1f00
    void SetRotate_5b20b0(float x, float y, float z);        // 0x5b20b0
    void Attach_5b2470(void* rwMat, bool own);               // 0x5b2470
    void Attach_5b2770(void* rwMat, bool own);               // 0x5b2770
};

struct CColSphere_6cfae0 {
    void Set_41aa80(float r, void* center, unsigned char mat, unsigned char piece, unsigned char light); // 0x41aa80
};

struct CPad_6cfae0 {
    void StartShake_550480(short time, unsigned char freq, unsigned int delay); // 0x550480
    short GetSteeringLeftRight_550550();                                        // 0x550550
    short GetCarGunUpDown_5505d0();                                             // 0x5505d0
    short GetCarGunLeftRight_550610();                                          // 0x550610
    short GetCarGunFired_5509f0();                                              // 0x5509f0
    short GetHandBrake_550a50();                                                // 0x550a50
    short GetBrake_550a90();                                                    // 0x550a90
    bool GetExitVehicle_550ae0();                                               // 0x550ae0
    short GetAccelerate_550e10();                                               // 0x550e10
};

struct CEntity_6cfae0 {
    void* GetPos_404b30();                      // 0x404b30
    void SetPosn_4259e0(void* pos);             // 0x4259e0
    void* GetColModel_545010();                 // 0x545010
    bool GetIsOnScreen_54d750();                // 0x54d750
    bool GetIsOnScreenComplex_54d7a0();         // 0x54d7a0
    void UpdateRwFrame_542460();                // 0x542460
    void SetMatrix_560620(void* mat);           // 0x560620
    void SimpleToRwMat_560070(void* rwMat);     // 0x560070
    void CleanUpOldReference_568cf0(void* ref); // 0x568cf0
    void RegisterReference_568e60(void* ref);   // 0x568e60
};

struct CPhysical_6cfae0 {
    void ResetMoveSpeed_5537f0();                                                                  // 0x5537f0
    void ResetTurnSpeed_553850();                                                                  // 0x553850
    void ApplyMoveForce_5539e0(float x, float y, float z);                                         // 0x5539e0
    void ApplyTurnForce_553a40(float fx, float fy, float fz, float px, float py, float pz);        // 0x553a40
    void ApplyForce_553b20(float fx, float fy, float fz, float px, float py, float pz, bool flag); // 0x553b20
    void* GetSpeed_553ca0(void* out, float x, float y, float z);                                   // 0x553ca0
};

struct CVehicle_6cfae0 {
    void SetComponentVisibility_70c870(void* frame, int state); // 0x70c870
    void RemoveRefsToVehicle_70bd20();                          // 0x70bd20
    bool CanDoorsBeDamaged_70bf10();                            // 0x70bf10
    void SetTowLink_70c480(int a0);                             // 0x70c480
    void ProcessDelayedExplosion_712320();                      // 0x712320
    void AttachTrailer_719ed0(int a0, int a1);                  // 0x719ed0
    void Func_6df8c0(int a0, int a1);                           // 0x6df8c0
};

struct CPed_6cfae0 {
    bool IsPlayer_5fb9a0();       // 0x5fb9a0
    void* GetPlayerInfo_6260e0(); // 0x6260e0
    void Func_6290b0();           // 0x6290b0
};

struct CTaskManager_6cfae0 {
    void* FindActiveTaskByType_6ad8f0(int type); // 0x6ad8f0
    void* GetActiveTask_6adb90();                // 0x6adb90
};

struct CFxSystem_6cfae0 {
    void Play_4b1910();                                                                                   // 0x4b1910
    void Stop_4b19b0();                                                                                   // 0x4b19b0
    void Kill_4b1a10();                                                                                   // 0x4b1a10
    void AddParticle_4b1a90(void* pos, void* vel, float t, void* mult, float a, float b, float c, int d); // 0x4b1a90
    void SetConstTime_4b1c50(int idx, int val);                                                           // 0x4b1c50
    void SetOffsetPos_4b1ca0(void* pos);                                                                  // 0x4b1ca0
    void SetRateMult_4b1d00(int a0, float val);                                                           // 0x4b1d00
    int GetPlayStatus_4b1fb0();                                                                           // 0x4b1fb0
    void SetLocalParticles_4b1fc0(int a0);                                                                // 0x4b1fc0
};

struct CFxPrtMult_6cfae0 {
    char data[0x1c];
    void Ctor_4b2970();                                                                     // 0x4b2970
    void SetUp_4b29d0(float r, float g, float b, float a, float size, float x, float life); // 0x4b29d0
};

struct CFx_6cfae0 {
    void AddTankFire_4a77c0(void* pos, void* dir); // 0x4a77c0
};

struct CEventGlobalGroup_6cfae0 {
    void Add_4b2b30(void* ev, int a1); // 0x4b2b30
};

struct CEventHeliDust_6cfae0 {
    char data[0x1c];
    void Ctor_4ba010(void* veh, float dist); // 0x4ba010
    void Dtor_4ba0b0();                      // 0x4ba0b0
};

struct CObject_6cfae0 {
    void* Ctor_5b8f40(int model, bool create);                                               // 0x5b8f40
    void ObjectDamage_5b7ee0(float imp, void* pos, void* normal, void* damager, int weapon); // 0x5b7ee0
};

struct CAudio_6cfae0 {
    void AddAudioEvent_501ec0(int ev, float a);                      // 0x501ec0
    void AddFlyingComponentEvent(int ev, void* p);                   // 0x503100
    void ReportFrontendAudioEvent_5130c0(int ev, int a1, void* p);   // 0x5130c0
    void AddAudioEvent_517080(float vol, float x, float y, float z); // 0x517080
};

struct CCamera_6cfae0 {
    void CamShake_4b32e0(float a, float b, float c); // 0x4b32e0
};

struct CWeapon_6cfae0 {
    void FireInstantHit_76df20(int type, int time);                            // 0x76df20
    void FireAreaEffect_76e050(void* owner, void* origin, void* dir, float a); // 0x76e050
};
