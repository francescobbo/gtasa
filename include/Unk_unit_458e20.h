#pragma once

// Helper declarations for unit_458e20.cpp (no class/struct definitions in .cpp).

struct CUnk458_PedIntel {
    int GetTaskJetPack(); // 0x61d4b0
};

struct CUnk458_Camera {
    float GetFov();                                                        // 0x5173f0
    void SetCamOnEntity(void* entity, int mode, int switchStyle, int unk); // 0x518f70
    void SetFadeColour(int a);                                             // 0x518960
};

struct CUnk458_Wanted {
    int GetWantedLevel();           // 0x41cd20
    void SetWantedLevel(int level); // 0x626b30
};

struct CUnk458_TaskComplex {
    void* Ctor_6a6d70(int a, float b, int c, int d); // 0x6a6d70
};

struct CUnk458_Event {
    void Ctor_4b82d0(int a, void* b, int c); // 0x4b82d0
    void Dtor_4b8320();                      // 0x4b8320
};

struct CUnk458_EventGroup {
    void Add(void* ev, int a); // 0x4b2b30
};

struct CUnk458_Weapon {
    char Func_76dcb0(); // 0x76dcb0
};

struct CUnk458_Vehicle {
    void* Ctor_Automobile(int model, int createdBy, bool setupSuspension); // 0x6def80
    void* Ctor_Bike(int model, int createdBy);                             // 0x6fdb00
    void* Ctor_Heli(int model, unsigned int createdBy);                    // 0x6f8a10
    float GetHeightAboveRoad();                                            // 0x546c30
    void SetHeading(float angle);                                          // 0x5b1f00
    void RegisterReference(void** ref);                                    // 0x568e60
    void CleanUpOldReference(void** ref);                                  // 0x568cf0
};

struct CUnk458_VehVtable {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23(int a); // +0x5c
};
