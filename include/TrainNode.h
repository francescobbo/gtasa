#pragma once
#include "Vector.h"
// A train track node (10 bytes): position * 8 (shorts), distance along the track * 3 (+6), lighting and its flag.
// Layout from the accessors at 0x705580.. and the track code of src/Entity/Vehicle/Train.cpp (10-byte records indexed by
// 5 shorts). The name is gta-reversed's (CTrainNode, the same accessors by behaviour). This was two headers and two
// names (CTrainNode here, CTrainNode_705 in TrainNode_705.h): one class.
struct CTrainNode {
    unsigned char GetLightingFromCollision();        // 0x706260 lighting below the node (cached) (gta-reversed, by behaviour)
    void SetX(float v);                 // 0x705580
    void SetY(float v);                 // 0x7055a0
    void SetZ(float v);                 // 0x7055c0
    float GetX();                       // 0x7055e0
    float GetY();                       // 0x705600
    float GetZ();                       // 0x705620
    CVector GetPosition();              // 0x705640 the position (x, y, z) / 8, by value
    void SetDistanceFromStart(float v); // 0x705680
    float GetDistanceFromStart();       // 0x7056c0
    float Func_41c710();                // 0x41c710 a second out-of-line copy of GetX (Collision/ColStore.cpp)
    float Func_41c730();                // 0x41c730 a second out-of-line copy of GetY (Collision/ColStore.cpp)
    float Func_6f3ec0();                // 0x6f3ec0 a third out-of-line copy of GetZ (CarGenerator.cpp)
    void Func_6f3f20(float v);          // 0x6f3f20 a second out-of-line copy of SetZ (CarGenerator.cpp)
    short x, y, z;                      // +0x0 * 8
    unsigned short dist;                // +0x6 * 3
    unsigned char light;                // +0x8
    char flags;                         // +0x9
};
typedef char CTrainNode_size_check[sizeof(CTrainNode) == 10 || sizeof(void*) != 4 ? 1 : -1];
extern CTrainNode* gTrackNodes_cb91d8[4]; // 0xcb91d8
