#pragma once
#include "Rect.h"

// Inline CRect constructor in Android argument order.
struct FrontendRect : CRect {
    FrontendRect(float l, float t, float r, float b) {
        left = l;
        top = t;
        right = r;
        bottom = b;
    }
};
