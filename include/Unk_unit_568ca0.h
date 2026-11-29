#pragma once

struct CUnkPedView_568ca0 {
    void Func_617570(void* ped); // 0x617570
    void Func_618480();          // 0x618480
    unsigned char Func_5ff890(int weapon); // 0x5ff890
};

struct CUnkEntView_568ca0 {
    char Func_546c10();          // 0x546c10
    void Func_5537f0();          // 0x5537f0
};

struct CUnkVecView_568ca0 {
    float x, y, z;
    void Normalize();            // 0x5b3380
};

struct CStatEntry_568ca0 {
    unsigned short id;
    unsigned char type;
    unsigned char alwaysShow;
    unsigned char special;
    unsigned char pad;
};
