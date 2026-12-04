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
    // layout from the accesses of its methods only: the class is not identified, its size is unknown
    char pad_0[0x14];
    char *field_14;       // +0x14
    char pad_18[0xc];
    float field_24;       // +0x24
    float field_28;       // +0x28
    char pad_2c[0x2];
    unsigned char field_2e; // +0x2e
};

struct CStaticDtor_4dd {
    void* DeletingDtor_4dda10(unsigned char flags);
    char pad[0x14];
};
