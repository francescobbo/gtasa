#pragma once

struct CAnimBlendNode_4da040 {
    bool NextKeyFrameNoCalc_4da040();
    bool UpdateTime_4da6a0();
    float theta0;        // +0x0
    float theta1;        // +0x4
    short frameA;        // +0x8
    short frameB;        // +0xa
    float remainingTime; // +0xc
    char* seq;           // +0x10
    char* assoc;         // +0x14
};

struct CAnimQuat_4da {
    void Copy_4da5e0(const CAnimQuat_4da* src);
    unsigned int w[4];
};

struct CAnimAssoc_4db {
    void UpdateTimeStep_4db9f0(float timeStep, float timeScale);
};

struct CStaticDtor_4dd {
    void* DeletingDtor_4dda10(unsigned char flags);
    char pad[0x14];
};
