#pragma once
// name inferred: same layout as CCamera (Camera.h +0x24 is inside its unnamed bytes): the one camera field
// setter (0x4683b0) whose field has no name in Camera.h yet; 0x4682f0 copies its first int
class CCameraCutFlags {
public:
    void Func_4683b0(float a0); // 0x4683b0
    int field_0; // +0x0
    char pad_4[0x20];
    float field_24; // +0x24
};
