#pragma once
#include "Vector.h"

class CDraft_5483f0 {
public:
    void Draft_5491a0(void* pos, void* mat);
    bool Draft_549520(short slot);
    void Draft_549560();
    int Draft_549640(CVector* pos, float radius);
    void Draft_5499a0();
    void Draft_5499e0();
    void Draft_549b00();
    unsigned char* Draft_549b70(char force);
    unsigned char* Draft_549c30(float x, float y, float z, float size, int a5, void* creator, int time, char gen, int); // 0x549c30 ret 0x24: last arg never read
    unsigned char* Draft_549da0(int entity, int creator, float size, int a4, int time, unsigned char gen);
    int Draft_549fb0(float* pos, int entity, int a3, int a4, char gen, int size);
    bool Draft_550910();
    int Draft_5509a0();
    int Draft_550b90(int ped);
    bool Draft_5510e0();
    bool Draft_551560();
    bool Draft_5515b0();
    unsigned short Draft_551600(int ped);
    short Draft_551700(int ped);
    int Draft_5518b0();
    int Draft_5519c0();
    void Draft_552730(short param_2, char param_3, float x, float y, float z); // 0x552730 only within 0x8a1ff0 of the camera
    void Draft_552810(float param_2, float param_3);
};

class CDraftCall_5483f0 {
public:
    void Call_4b1a10();
    int Call_4b1200(const char* name, void* pos, void* mat, int flag);
    void Call_4b1910();
    void Call_568cf0(void* ref);
    void Call_568e60(void* ref);
    void Call_4b0db0(int fx);
    char Call_5ff670();
    unsigned int Call_6f55c0();
    char Call_5fb9a0();
    void Call_6f55a0(int v);
    void Call_549220();
    void Call_5491a0(void* pos, void* mat);
    unsigned char* Call_549b70(char force);
    unsigned char* Call_549c30(float x, float y, float z, float size, int a5, void* creator, int time, char gen, int a9);
    void Call_548b80();
    void Call_5524d0(int a, int b);
    int* Call_41a460();
    void Call_549b00();
    void Call_562170();
    int Call_61d310();
    int Call_6adb90();
    char Call_516ee0();
};
