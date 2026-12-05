#pragma once
// Helper declarations for rough first drafts in src/Entity/Vehicle/Automobile.cpp.

struct CPanel_6cfae0 {
    void SetPanel(int a0, int a1, float a2); // 0x6f6470
};

struct CColSphere_6cfae0 {
    void Set_41aa80(float r, void* center, unsigned char mat, unsigned char piece, unsigned char light); // 0x41aa80
};

struct CPad_6cfae0 {
    void StartShake_550480(short time, unsigned char freq, unsigned int delay); // 0x550480
    short GetSteeringLeftRight();                                        // 0x550550
    short GetCarGunUpDown();                                             // 0x5505d0
    short GetCarGunLeftRight();                                          // 0x550610
    short GetCarGunFired();                                              // 0x5509f0
    short GetHandBrake();                                                // 0x550a50
    short GetBrake();                                                    // 0x550a90
    bool GetExitVehicle();                                               // 0x550ae0
    short GetAccelerate();                                               // 0x550e10
};

struct CEntity_6cfae0 {
    void* GetPosition();                      // 0x404b30
    void SetPosnV(void* pos);             // 0x4259e0
    void* GetColModel();                 // 0x545010
    bool BloodOn();                // 0x54d750
    bool GetIsOnScreenComplex();         // 0x54d7a0
    void UpdateRwFrame();                // 0x542460
    void SetMatrix_560620(void* mat);           // 0x560620
    void UpdateRwMatrix(void* rwMat);     // 0x560070
    void CleanUpOldReference(void* ref); // 0x568cf0
    void RegisterReference(void* ref);   // 0x568e60
};

struct CPhysical_6cfae0 {
    void AddToMovingList();                                                                  // 0x5537f0
    void RemoveFromMovingList();                                                                  // 0x553850
    void ApplyMoveForce(float x, float y, float z);                                         // 0x5539e0
    void ApplyTurnForce(float fx, float fy, float fz, float px, float py, float pz);        // 0x553a40
    void ApplyForce(float fx, float fy, float fz, float px, float py, float pz, bool flag); // 0x553b20
    void* GetSpeedAtPoint(void* out, float x, float y, float z);                                   // 0x553ca0
};

struct CVehicle_6cfae0 {
    void SetComponentVisibility(void* frame, int state); // 0x70c870
    void RemoveRefsToVehicle();                          // 0x70bd20
    bool CanDoorsBeDamaged();                            // 0x70bf10
    void SetTowLink_70c480(int a0);                             // 0x70c480
    void ProcessDelayedExplosion();                      // 0x712320
    void UpdateTrailerLink(int a0, int a1);                  // 0x719ed0
    void Func_6df8c0(int a0, char a1);                          // 0x6df8c0
};

struct CPed_6cfae0 {
    bool IsPlayer();       // 0x5fb9a0
    void* GetPad(); // 0x6260e0
    void Func_6290b0();           // 0x6290b0
};

struct CTaskManager_6cfae0 {
    void* FindActiveTaskByType(int type); // 0x6ad8f0
    void* GetSimplestActiveTask();                // 0x6adb90
};

struct CFxSystem_6cfae0 {
    void Play();                                                                                   // 0x4b1910
    void Stop();                                                                                   // 0x4b19b0
    void Kill();                                                                                   // 0x4b1a10
    void AddParticle(void* pos, void* vel, float t, void* mult, float a, float b, float c, int d); // 0x4b1a90
    void SetConstTime_4b1c50(int idx, int val);                                                           // 0x4b1c50
    void SetOffsetPos(void* pos);                                                                  // 0x4b1ca0
    void SetRateMult_4b1d00(int a0, float val);                                                           // 0x4b1d00
    int GetPlayStatus();                                                                           // 0x4b1fb0
    void SetLocalParticles(int a0);                                                                // 0x4b1fc0
};

struct CFx_6cfae0 {
    void AddTankFire(void* pos, void* dir); // 0x4a77c0
};

struct CObject_6cfae0 {
    void TakeDamage(float imp, void* pos, void* normal, void* damager, int weapon); // 0x5b7ee0
};

struct CAudio_6cfae0 {
    void AddAudioEvent(int ev, float a);                      // 0x501ec0
    void AddFlyingComponentEvent(int ev, void* p);                   // 0x503100
    void ReportWeaponEvent(int ev, int a1, void* p);   // 0x5130c0
    void CamShake(float vol, float x, float y, float z); // 0x517080
};

struct CWeapon_6cfae0 {
    void FireInstantHit_76df20(int type, int time);                            // 0x76df20
    void FireAreaEffect_76e050(void* owner, void* origin, void* dir, float a); // 0x76e050
};
