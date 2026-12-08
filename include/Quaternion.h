#pragma once
// CQuaternion: shared class of the units' copies CQuaternion_4d3, CQuaternion_5b2 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CQuaternion {
public:
    void Get(struct RwMatrix* rwMatrix);                                 // 0x5b27a0 the rotation into a RwMatrix (gta-reversed)
    void Normalise();                                            // 0x4dbc80 (Animation/AnimBlendAggregate.cpp: the interpolated frame's rotation)
    void Set(struct CVector* axis, float angle);                  // 0x5b2e20 from an axis and an angle (gta-reversed Set(RwV3d*, float))
    void Multiply(const CQuaternion* p0, const CQuaternion* p1); // 0x5b2890 this = p0 * p1, Hamilton product (gta-reversed Multiply(a, b): name by behaviour)
    void Func_5b2930(const float* m);                            // 0x5b2930
    void Func_5b2b10(const float* m);                            // 0x5b2b10 (the copy's Set(const float*): renamed, Set is taken by the axis overload)
    void Func_5b2d00(float rx, float ry, float rz);              // 0x5b2d00
    void Func_5b2e80(float* rx, float* ry, float* rz);           // 0x5b2e80
    void GetAxisAngle(struct CVector* axis, float* angle);        // 0x5b2f90
    void Slerp(const CQuaternion* a, const CQuaternion* b, float theta, float invSinTheta, float t); // 0x5b2ff0
    void SlerpWithComputedTheta(const CQuaternion* a, const CQuaternion* b, float t);                // 0x5b3110
    void Copy(const CQuaternion* src);                                                               // 0x4da5e0 (Animation/AnimBlendAggregate.cpp; was CAnimQuat_4da)
    float x, y, z, w;                                          // +0x0 gta-reversed
};
