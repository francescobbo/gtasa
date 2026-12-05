#pragma once
// CQuaternion: shared class of the units' copies CQuaternion_4d3, CQuaternion_5b2 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CQuaternion {
public:
    void Get(float* rwMatrix);                                   // 0x5b27a0 the rotation into a RwMatrix (gta-reversed)
    void Set(class CVector* axis, float angle);                  // 0x5b2e20 from an axis and an angle (gta-reversed Set(RwV3d*, float))
    void Multiply(const CQuaternion* p0, const CQuaternion* p1); // 0x5b2890 this = p0 * p1, Hamilton product (gta-reversed Multiply(a, b): name by behaviour)
    float x, y, z, w;                                            // +0x0 gta-reversed
};
