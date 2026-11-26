#pragma once
// The camera (0xbfc448; CCamera is its RTTI name) and its parts. Layout from the matched ctor 0x527ae0
// and the camera functions in src/unit_516ff4.cpp; fields not listed are still read by offset there.
#include "Matrix.h"
#include "Placeable.h"

// a sub-camera (three of them in the camera object, 0x238 bytes each; layout not reconstructed).
// Offsets used so far: +0xc mode (short), +0x28 state, +0xb4 fov, +0x148 target position,
// +0x190 front, +0x19c source, +0x1a8 previous source, +0x1b4 up, +0x21c target entity.
struct CCam_51ae10 {
    CCam_51ae10() { Func_51ae10(); } // 0x524790
    ~CCam_51ae10() {}                // 0x515d30
    void Func_51ae10();
    char pad[0x238];
};
// 4-byte element of the camera's array at +0x960 (cleared by its ctor 0x515d10)
struct CCamElem4_960 {
    CCamElem4_960() { field_0 = 0; } // 0x515d10
    ~CCamElem4_960() {}               // 0x515d20
    int field_0;
};
// a CMatrix whose ctor clears the attached rw matrix and that destroys it (0x5b1130)
struct CCamMatrix : CMatrix {
    CCamMatrix() { m_attached = 0; m_ownsAttached = 0; }
    ~CCamMatrix(); // 0x5b1130
};
// 0x10-byte element of the camera's array at +0xcf4 (defaults from its ctor 0x51adf0)
struct CCamElem16_cf4 {
    CCamElem16_cf4() { field_0 = -1; field_4 = 1.0f; field_8 = 1.0f; field_c = 0.0f; } // 0x51adf0
    ~CCamElem16_cf4(); // 0x515d60
    int field_0;
    float field_4, field_8, field_c;
};
// 0xbfc448, the camera object. Methods by address; most camera functions still use local
// placeholder structs with raw offsets (B/W/D/F in src/unit_516ff4.cpp).
class CCamera : public CPlaceable {
public:
    CCamera();  // 0x527ae0
    ~CCamera(); // 0x516f00
    void Func_519b00();
    void Func_518880(void* rwCamera);
    void Fade(float time, short dir); // 0x5172f0: start a screen fade (dir 1 = to clear)
    void GetScreenRect_517220(struct CRect* r); // 0x517220 the picture area (without the widescreen borders)
    void DrawBorders_521770();                  // 0x521770 the black widescreen borders
    void Func_517d00();                      // 0x517d00: fade step
    void Func_517e30();                      // 0x517e30: sound fade step
    void RestoreWithJumpCut(int a, int b, int c); // 0x518690  (from unit_443e60.cpp)
    void Func_5176c0(int a0); // 0x5176c0  (from unit_516ff4.cpp)
    void Func_518000(); // 0x518000  (from unit_516ff4.cpp)
    void Func_518a40(CVector* pos, CVector* target, CVector* up, float* fov); // 0x518a40  (from unit_516ff4.cpp)
    void Func_518b30(); // 0x518b30  (from unit_516ff4.cpp)
    void Func_521f00(int a0, int a1); // 0x521f00  (from unit_516ff4.cpp)
    void Func_522b30(); // 0x522b30  (from unit_516ff4.cpp)
    void Func_5233d0(); // 0x5233d0  (from unit_516ff4.cpp)
    void Func_523440(); // 0x523440  (from unit_516ff4.cpp)
    void Func_5234b0(); // 0x5234b0  (from unit_516ff4.cpp)
    void Func_527d90(); // 0x527d90  (from unit_516ff4.cpp)
    void Func_536010(); // 0x536010  (from unit_516ff4.cpp)
    void Func_5397c0(); // 0x5397c0  (from unit_516ff4.cpp)
    unsigned Func_5174a0();                     // 0x5174a0  (from unit_5c04d8.cpp)
    char pad_18[0x2a - 0x18];
    unsigned char field_2a;           // +0x2a set on a cut (heading jump, mode change), cleared each frame
    char pad_2b[0x53 - 0x2b];
    unsigned char field_53;           // +0x53
    char pad_54[0x58 - 0x54];
    unsigned char field_58;           // +0x58 blending between the sub-cameras (start +0x78, length +0x7c)
    unsigned char field_59;           // +0x59 the active sub-camera (0 or 1)
    char pad_5a[0x174 - 0x5a];
    CCam_51ae10 m_cams[3];            // +0x174
    char pad_81c[0x954 - 0x81c];
    void* field_954;                  // +0x954 the RenderWare camera (0x518880)
    char* field_958;                  // +0x958 the followed entity (a registered reference)
    char pad_95c[0x960 - 0x95c];
    CCamElem4_960 field_960[4];       // +0x960
    char pad_970[4];
    CCamMatrix field_974;             // +0x974 (the placeable's matrix; written each frame by 0x5397c0)
    CCamMatrix field_9bc;             // +0x9bc (six separate members: the ctors are unrolled)
    CCamMatrix field_a04;             // +0xa04 (attached to the rw camera's frame, 0x518880)
    CCamMatrix field_a4c;             // +0xa4c the inverse of +0x974 (0x521f00)
    CCamMatrix field_a94;             // +0xa94
    CCamMatrix field_adc;             // +0xadc
    char pad_b24[0xc54 - 0xb24];
    float field_c54;                  // +0xc54
    float field_c58;                  // +0xc58
    char pad_c5c[0xca0 - 0xc5c];
    int field_ca0;                    // +0xca0
    char pad_ca4[0xcf4 - 0xca4];
    CCamElem16_cf4 field_cf4[5];      // +0xcf4 (the object is at least 0xd44 bytes)
};
