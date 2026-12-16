#pragma once
#include <math.h>

class CMatrix;

// RenderWare's 3-float vector. The game's CVector derives from it (as in the SDK), so a CVector*
// goes to RwV3d* with no cast and a bare RwV3d (e.g. RwMatrix::pos) needs a real copy to become a
// CVector (that conversion is what some callers' argument-copy scheduling depends on).
struct RwV3d {
    float x, y, z;
};

struct CVector : public RwV3d {
    CVector() {} // 0x404370: components intentionally uninitialized
    CVector(float x, float y, float z) { this->x = x; this->y = y; this->z = z; } // 0x406ea0
    CVector(const RwV3d& v) { RwV3d::operator=(v); } // SDK-style V3d -> game vector copy

    void Set(float x, float y, float z) {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    float MagnitudeSqr() const { return x * x + y * y + z * z; } // 0x406f30
    float MagnitudeSqrCall() const; // 0x406f30 MagnitudeSqr's emitted copy, for the sites where the original calls it instead of expanding it (0x559bff)
    float Magnitude2D() const { return sqrt(x * x + y * y); } // 0x406ec0
    float Magnitude() const { return sqrt(x * x + y * y + z * z); } // 0x408600
    float MagnitudeCall() const; // 0x408600 out-of-line copy of Magnitude, called at 0x6f2abd

    void Normalise(); // 0x5b3380
    // Returns the old length, or 1 for a nonpositive squared length.
    float NormaliseAndMag() { // 0x5b33f0
        float lenSq = y * y + x * x + z * z;
        if (lenSq <= 0.0f) {
            x = 1.0f;
            return 1.0f;
        }
        float inv = 1.0f / sqrtf(lenSq);
        x *= inv;
        y *= inv;
        z *= inv;
        return 1.0f / inv;
    }

    CVector& operator+=(const CVector& v) { // emitted copy at 0x410350
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    CVector& operator-=(const CVector& v) { // 0x406f00
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    CVector operator-() const { return CVector(-x, -y, -z); }
    CVector& operator*=(float f) { // 0x41ab70
        x = x * f;
        y = y * f;
        z = z * f;
        return *this;
    }
    CVector& operator/=(float f) { // 0x410410
        float g = 1.0f / f;
        x = x * g;
        y = y * g;
        z = z * g;
        return *this;
    }

    // Destination-writing operations; names inferred from behaviour.
    void Sum(const CVector& a, const CVector& b) { // 0x41ab10
        x = a.x + b.x;
        y = a.y + b.y;
        z = a.z + b.z;
    }
    void Difference(const CVector& a, const CVector& b) { // 0x41ab40
        x = a.x - b.x;
        y = a.y - b.y;
        z = a.z - b.z;
    }
    // The destination must be distinct from the inputs.
    void Cross(const CVector& a, const CVector& b) { // 0x758680
        x = a.y * b.z - a.z * b.y;
        y = a.z * b.x - a.x * b.z;
        z = a.x * b.y - b.x * a.y;
    }
    void Scale(const CVector& v, float f) { // 0x60d090
        x = v.x * f;
        y = v.y * f;
        z = v.z * f;
    }

    void FromMultiply(CMatrix* m, CVector* v); // 0x5b3160: rotation and translation
    void FromMultiply3x3(CMatrix* m, CVector* v); // 0x5b31c0: rotation
};
typedef char CVector_size_check[sizeof(CVector) == 0xc ? 1 : -1];

inline float DotProduct(const CVector& a, const CVector& b) { // 0x410150
    return a.y * b.y + a.x * b.x + a.z * b.z;
}

// + - * build the result with the 3-float constructor, as Android's CVector (debug info) does
inline CVector operator+(const CVector& a, const CVector& b) { // 0x410200
    return CVector(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline CVector operator-(const CVector& a, const CVector& b) { // 0x410240
    return CVector(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline CVector operator*(float f, const CVector& v) { // 0x410280
    return CVector(f * v.x, f * v.y, f * v.z);
}
inline CVector operator*(const CVector& v, float f) { // 0x4102b0
    return f * v;
}
CVector operator/(const CVector& v, float f); // 0x4102e0 (out of line in the original: the callers call it)

CVector CrossProduct(const CVector& a, const CVector& b); // 0x5b3220

bool VectorsDiffer(const CVector* a, const CVector* b); // 0x46fd70
// CrossProduct with its hidden return pointer explicit. Process_WheelCam uses a scratch vector.
CVector* CrossProductPtr(CVector* out, const CVector* a, const CVector* b); // 0x5b3220
