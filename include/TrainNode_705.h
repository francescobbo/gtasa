#pragma once
// A train track node (10 bytes): position * 8 (shorts), distance along the track * 3 (+6), lighting and its flag.
// Layout from the accessors at 0x705580.. and the track code of src/Entity/Vehicle/Train.cpp (10-byte records indexed by
// 5 shorts). Name: Train.cpp's CTrainNode_705 (gta-reversed calls the same record CTrainNode, same behaviour of the accessors).
struct CTrainNode_705 {
    unsigned char Func_706260();        // 0x706260 lighting below the node (cached)
    void SetX(float v);                 // 0x705580
    void SetY(float v);                 // 0x7055a0
    void SetZ(float v);                 // 0x7055c0
    float GetX();                       // 0x7055e0
    float GetY();                       // 0x705600
    float GetZ();                       // 0x705620
    void Func_705640(float* out);       // 0x705640 the position (x, y, z) / 8
    void SetDistanceFromStart(float v); // 0x705680
    float GetDistanceFromStart();       // 0x7056c0
    float Func_41c710();                // 0x41c710 a second out-of-line copy of GetX (unit_41b0e0)
    float Func_41c730();                // 0x41c730 a second out-of-line copy of GetY (unit_41b0e0)
    short x, y, z;                      // +0x0 * 8
    unsigned short dist;                // +0x6 * 3
    unsigned char light;                // +0x8
    char flags;                         // +0x9
};
typedef char CTrainNode_705_size_check[sizeof(CTrainNode_705) == 10 || sizeof(void*) != 4 ? 1 : -1];
extern CTrainNode_705* gTrackNodes_cb91d8[4]; // 0xcb91d8
