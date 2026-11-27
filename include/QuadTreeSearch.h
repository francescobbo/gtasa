#pragma once
// CQuadTreeSearch: shared class of the units' copies CQuadTreeSearch_404, CQuadTreeSearch_41b, CQuadTreeSearch_568 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CQuadTreeSearch {
public:
    void ForAllMatching(float* pos, void (*cb)(float*, void*)); // 0x5685e0  (from unit_4045f0.cpp)
};
