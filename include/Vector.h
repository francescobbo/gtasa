#pragma once
// 3 floats (positions, directions, speeds). Name ours; replaces the per-file CVector_<addr> copies.
class CMatrix;
struct CVector {
    float x, y, z;
    CVector* Set_406ea0(float x, float y, float z); // 0x406ea0 (a ctor in the original: returns this; CVector stays an aggregate)
    CVector* Func_404370();                         // 0x404370 the original's empty default ctor (mov eax,ecx; ret)
    void Func_421c80(float x, float y, float z);    // 0x421c80 plain setter (out-of-line copy in the collision unit)
    void Func_4681d0(float x, float y, float z);    // 0x4681d0 plain setter (out-of-line copy in the route unit)
    void Func_674cf0(float x, float y, float z);    // 0x674cf0 plain setter (out-of-line copy in src/Entity/Vehicle/CarEnterExit.cpp)
    void Sum(CVector* a, CVector* b);       // 0x41ab10 this = a + b (out-of-line copy of operator+) (gta-reversed, by behaviour)
    void Difference(CVector* a, CVector* b);       // 0x41ab40 this = a - b (out-of-line copy of operator-) (gta-reversed, by behaviour)
    void Cross_OG(CVector* a, CVector* b);       // 0x758680 this = a x b (cross product) (gta-reversed, by behaviour)
    void FromMultiply(CMatrix* m, CVector* v);       // 0x5b3160 m * v plus m's translation (gta-reversed, by behaviour)
    void FromMultiply3x3(CMatrix* m, CVector* v);       // 0x5b31c0 m * v, rotation only (gta-reversed, by behaviour)
    void Normalise();                               // 0x5b3380 to unit length (1, 0, 0 when zero)
    float NormaliseAndMag();                        // 0x5b33f0 the same, returning the old length (1 when zero)
    float Magnitude2D();                            // 0x406ec0 sqrt(x*x + y*y)
    CVector& operator-=(const CVector& v);          // 0x406f00
    CVector& operator+=(const CVector& v) {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    } // inline in the original (0x555cd0)
    CVector& operator/=(float f);                                      // 0x410410
    CVector& operator*=(float f);                                      // 0x41ab70
    float MagnitudeSqr();                                              // 0x406f30
    void Func_60d090(CVector* p0, float a1);                           // 0x60d090 this = p0 * a1 (out-of-line copy of operator*(CVector, float))
    float Magnitude();                                                 // 0x408600
    float MagnitudeSqrInline() const { return x * x + y * y + z * z; } // MagnitudeSqr (0x406f30) where the original inlines it
};
float DotProduct(const CVector& a, const CVector& b); // 0x410150
// Callers that need the dot-product body visible to MSVC. It can also emit the original out-of-line call.
inline float DotProductInline(const CVector& a, const CVector& b) { return a.y * b.y + a.x * b.x + a.z * b.z; } // the body of DotProduct (0x410150)
CVector operator+(const CVector& a, const CVector& b);                                                          // 0x410200
CVector operator-(const CVector& a, const CVector& b);                                                          // 0x410240
CVector operator*(float f, const CVector& v);                                                                   // 0x410280
CVector operator*(const CVector& v, float f);                                                                   // 0x4102b0
CVector operator/(const CVector& v, float f);                                                                   // 0x4102e0 (by value; the definition is the pointer form DivideVector, see Collision/CollisionTests.cpp)
CVector* CrossProduct(CVector* out, const CVector* a, const CVector* b);                                        // 0x5b3220
// the same by value, as the original declared it, and the inline wrapper the original called it
// through (argument register order; result temporaries share stack slots as in the original)
CVector CrossProduct(const CVector& a, const CVector& b); // 0x5b3220
inline CVector CrossProductV(const CVector& a, const CVector& b) { return CrossProduct(a, b); }
extern CVector g_ca8298; // 0xca8298
