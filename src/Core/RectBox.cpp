// Boundary: unproven: objmap low at 0x568a40; the CRect and CBox helpers that follow AddItem in the unit (0x568a40-0x568be0)
#include "Vector.h"
#include "RdataConsts.h"
#include "PtrList.h"
#include "QuadTreeNode.h"
#include "QuadTreePool.h"
#include <windows.h>
#include "Placeable.h"
#include "Pool.h"
#include <stdio.h>
#include <new>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "PS2Keyboard.h"
#include "Rect.h"
#include "Box.h"
#include "ControllerCameraDrafts.h"
extern CQuadTreePool* gQuadTreePool; // 0xc019b0


// child index containing pos, or -1 in a leaf

// 0x568ab0
float* CRect::Func_568ab0(float* out) {
    double fw = right - left;
    if (fw < 0)
        fw = -fw;
    int w = (int)fw;
    double fh = top - bottom;
    if (fh < 0)
        fh = -fh;
    out[0] = (float)(rand() % w) + left;
    int h = (int)fh;
    out[1] = (float)(rand() % h) + bottom;
    return out;
}

// 0x568a40
bool CRect::Func_568a40(float a0, float a1) {
    if (a0 > left) {
        if (a0 < right) {
            if (a1 > bottom) {
                if (a1 < top) {
                    return true;
                }
                return false;
            }
        }
        return false;
    }
    return false;
}

// 0x568a90
CRect* CRect::Func_568a90(float a0, float a1, float a2, float a3) {
    left = a0;
    bottom = a1;
    right = a2;
    top = a3;
    return this;
}

// 0x568b40
bool CBox::Func_568b40(float a0, float a1, float a2) {
    if (a0 > min.x) {
        if (a0 < max.x) {
            if (a1 > min.y) {
                if (a1 < max.y) {
                    if (a2 > min.z) {
                        if (a2 < max.z) {
                            return true;
                        }
                        return false;
                    }
                }
                return false;
            }
        }
        return false;
    }
    return false;
}

// 0x568be0
float* CBox::Func_568be0(float* out) {
    int ix = (int)(max.x - min.x < 0 ? min.x - max.x : max.x - min.x);
    int iy = (int)(max.y - min.y < 0 ? min.y - max.y : max.y - min.y);
    double fz = max.z - min.z;
    int iz = (int)(fz < 0 ? -fz : fz);
    out[0] = (float)(rand() % ix) + min.x;
    out[1] = (float)(rand() % iy) + min.y;
    out[2] = (float)(rand() % iz) + min.z;
    return out;
}


// 0x568bb0
CBox* CBox::Func_568bb0(CVector mn, CVector mx) {
    min = mn;
    max = mx;
    return this;
}
