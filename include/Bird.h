#pragma once
#include "Vector.h"
// A bird of the flock (6 records of 0x44 at 0xcc9ee0; their count at 0xcc9edc). Name from behaviour (re3 CBirds).
struct CBird {
    CVector pos;              // +0x0
    CVector vel;              // +0xc
    CVector target;           // +0x18 wanted velocity
    float angle;              // +0x24
    unsigned time;            // +0x28 start
    int wingPeriod;           // +0x2c
    float size;               // +0x30
    float radius;             // +0x34 removed beyond this from the camera
    char flag;                // +0x38
    unsigned char colours[6]; // +0x39
    char active;              // +0x3f
    char circling;            // +0x40
    char pad_41[3];
};
typedef char CBird_size_check[sizeof(CBird) == 0x44 || sizeof(void*) != 4 ? 1 : -1];
