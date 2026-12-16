#pragma once

// name inferred: a position plus two signed chars scaled by 1/64 (0x71fbe0 / 0x71fc00), 16 bytes, no caller
class CPosWithFixedPoint {
public:
    CPosWithFixedPoint() {}                                                      // empty: 0x71fb10 fills an uninitialised one
    CPosWithFixedPoint(float x, float y, float z, float a, float b);             // 0x71fa50 (a, b scaled by 0x8a3400)
    CPosWithFixedPoint(float x, float y, float z, signed char a, signed char b); // 0x71fa90
    float GetScaledFieldC();                                                  // 0x71fbe0
    float GetScaledFieldD();                                                  // 0x71fc00
    void SetUnitY(); // sets (x,y,z) to (0,1,0) and clears both fixed-point bytes
    float GetY(); // 0x71fbc0 (name inferred)
    float GetZ(); // 0x71fbd0 (name inferred)
    float x, y, z;                                                        // +0x0, +0x4, +0x8
    signed char field_c;                                                  // +0xc
    signed char field_d;                                                  // +0xd
};
typedef char CPosWithFixedPoint_size_check[sizeof(CPosWithFixedPoint) == 0x10 || sizeof(void*) != 4 ? 1 : -1];
CPosWithFixedPoint* LerpPosWithFixedPoint(CPosWithFixedPoint* out, CPosWithFixedPoint from, CPosWithFixedPoint to, float t); // 0x71fb10
