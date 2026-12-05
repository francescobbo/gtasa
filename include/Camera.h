#pragma once
// The camera (0xbfc448; CCamera is its RTTI name) and its parts. Layout from the matched ctor 0x527ae0
// and the camera functions in src/unit_516ff4.cpp; fields not listed are still read by offset there.
#include <stdio.h>
#include "Matrix.h"
#include "Entity.h"
#include "Cam.h"

// 4-byte element of the camera's array at +0x960 (cleared by its ctor 0x515d10)
struct CCamElem4_960 {
    CCamElem4_960() { field_0 = 0; } // 0x515d10
    ~CCamElem4_960() {}              // 0x515d20
    int field_0;
};
// a CMatrix whose ctor clears the attached rw matrix and that destroys it (0x5b1130)
struct CCamMatrix : CMatrix {
    CCamMatrix() {
        m_attached = 0;
        m_ownsAttached = 0;
    }
    CCamMatrix(const CMatrix& m); // 0x5b2440 a copy (attached 0)
    ~CCamMatrix();                // 0x5b1130
};
// Func_5b2590 (Matrix.h) by value, as the original declared it (its result a temporary with a dtor)
CCamMatrix MatrixMul(const CMatrix& a, const CMatrix& b); // 0x5b2590
// 0x10-byte element of the camera's array at +0xcf4 (defaults from its ctor 0x51adf0)
struct CCamElem16_cf4 {
    CCamElem16_cf4() { // 0x51adf0
        field_0 = -1;
        field_4 = 1.0f;
        field_8 = 1.0f;
        field_c = 0.0f;
    }
    ~CCamElem16_cf4(); // 0x515d60
    int field_0;
    float field_4, field_8, field_c;
};
// 0xbfc448, the camera object. Methods by address; most camera functions still use local
// placeholder structs with raw offsets (B/W/D/F in src/unit_516ff4.cpp).
// Names from gta-reversed (CCamera): its bool/uint field order agrees with ours up to m_aCams (+0x174: the
// 0x59 active-cam byte and the 0x78/0x7c transition times match), so the fields up to there carry its names;
// the methods renamed from Func_<addr> have the same arguments and behaviour as theirs.
class CPed;
class CCamera : public CPlaceable {
public:
    __declspec(noinline) int Func_517500();                                                         // 0x517500
    bool Func_517580();                                                                             // 0x517580 the active sub-camera is in mode 16
    void Func_518450(CVector* p0);                                                                  // 0x518450
    __declspec(noinline) void SetPercentAlongCutScene(float pct);                                               // 0x5187e0
    void Func_519530(void* ped);                                                                    // 0x519530
    void Func_5195a0(CPed* p0);                                                                     // 0x5195a0
    void Func_5239e0();                                                                             // 0x5239e0
    bool Func_527c60(CVector* a, CVector* b, CVector* out, float r, float p, float* frac);          // 0x527c60
    void TakeControlAttachToEntity(int a, int veh, float* off, float* look, float f, unsigned short s, int mode); // 0x5190d0
    void Func_527c30();                                                                             // 0x527c30
    void Func_527bf0();                                                                             // 0x527bf0
    void Func_5184c0();                                                                             // 0x5184c0
    void Func_523380(float duration, int unused0, int unused1, int unused2, int unused3); // 0x523380 starts the blend 0x519a60 runs (ca0 = 1, c90 = 1.0, c94 = now, c98 = now + duration)
    void LerpFOV(float a, float b, float c, unsigned char d);                                  // 0x519ab0
    void Func_518500(char* entity);                                                                 // 0x518500 gta-reversed SetCameraDirectlyBehindForFollowPed_ForAPed_CamOnAString; 0x5185a0 is its ...InFront_... twin
    void Func_5185a0(char* ped);                                                                  // 0x5185a0
    float GetSourceHeightAboveGround_523a00();                                                      // 0x523a00
    CCamera();                                                                                      // 0x527ae0
    void CamShake(float strength, float x, float y, float z);                                       // 0x517080 gta-reversed name
    ~CCamera();                                                                                     // 0x516f00
    void Func_519b00();
    void Func_518880(void* rwCamera);
    void HandleCameraMotionForDucking(CPed* ped, CVector* source, CVector* target, char flag); // 0x5198a0 raises both z by the ducking offset it eases towards (name from gta-reversed: same behaviour)
    void Func_518960(unsigned int mode);                                     // 0x518960 gta-reversed SetZoomValueCamStringScript (the camera's first sub-camera target)
    void Fade(float time, short dir);                                         // 0x5172f0: start a screen fade (dir 1 = to clear)
    void GetScreenRect_517220(struct CRect* r);                               // 0x517220 the picture area (without the widescreen borders)
    void DrawBorders_521770();                                                // 0x521770 the black widescreen borders
    void ProcessFade();                                                       // 0x517d00: fade step
    void ProcessMusicFade();                                                       // 0x517e30: sound fade step
    __declspec(noinline) void RestoreWithJumpCut(char a, char b, char c);     // 0x518690  (from unit_443e60.cpp)
    double Func_517410();                                                     // 0x517410
    unsigned int Func_52adc0(float a, float b);                               // 0x52adc0
    void Func_520e50(float* a, float* b, float* c, float d);                  // 0x520e50
    void Func_5d99d0();                                                       // 0x5d99d0
    void Func_519280(short a);                                                // 0x519280
    void VectorMoveLinear(CVector* end, CVector* start, float dur, bool smooth);   // 0x519960
    void VectorTrackLinear(CVector* end, CVector* start, float dur, bool smooth);   // 0x5199e0
    void ProcessVectorTrackLinear(float t);                                                // 0x519b80
    void ProcessVectorMoveLinear(float t);                                                // 0x519c90
    void ProcessFOVLerp(float t);                                                // 0x519da0
    void Func_519710(void* ped);                                              // 0x519710
    void Func_5197b0(void* ped, CVector* a, CVector* b, bool noBlend);        // 0x5197b0
    void Func_523520(float t);                                                // 0x523520
    void Func_5176c0(bool a0);                                                // 0x5176c0  (from unit_516ff4.cpp)
    void Func_518000();                                                       // 0x518000  (from unit_516ff4.cpp)
    void Func_518a40(CVector* pos, CVector* target, CVector* up, float* fov); // 0x518a40  (from unit_516ff4.cpp)
    void Func_518b30();                                                       // 0x518b30  (from unit_516ff4.cpp)
    void CalculateDerivedValues(bool a0, bool a1);                                        // 0x521f00  (from unit_516ff4.cpp)
    void Func_522b30();                                                       // 0x522b30  (from unit_516ff4.cpp)
    void CalculateFrustumPlanes(bool second);                                            // 0x521d00 the frustum planes
    void ImproveNearClip(char* veh, char* ped, CVector* a, CVector* b);           // 0x523a30 near clip plane for the frame
    bool Func_52d7c0(CVector* a, CVector* b);                                 // 0x52d7c0 pulls a towards b when a swept sphere hits
    void Func_5233d0();                                                       // 0x5233d0  (from unit_516ff4.cpp)
    void Func_523440();                                                       // 0x523440  (from unit_516ff4.cpp)
    void Func_5234b0();                                                       // 0x5234b0  (from unit_516ff4.cpp)
    void Func_527d90();                                                       // 0x527d90  (from unit_516ff4.cpp)
    void Func_536010();                                                       // 0x536010  (from unit_516ff4.cpp)
    __forceinline void ApplyMode_536(char b176);                              // placeholder name (inline helper of Func_536010, unit_516ff4.cpp)
    // callees of Func_536010, declared by address (defined in unit_516ff4.cpp under other placeholder classes)
    __declspec(noinline) void Func_522050(int mode);                           // 0x522050
    bool Func_517620(int type, int* idx);                                      // 0x517620
    void Func_534b20();                                                        // 0x534b20
    void Func_534990();                                                        // 0x534990
    void Func_534cb0();                                                        // 0x534cb0
    void Func_534810();                                                        // 0x534810
    void Func_534690();                                                        // 0x534690
    void Func_5397c0();                                                        // 0x5397c0  (from unit_516ff4.cpp)
    unsigned Func_5174a0();                                                    // 0x5174a0  (from unit_5c04d8.cpp)
    int Func_517530();                                                         // 0x517530  (from unit_5c04d8.cpp)
    void Func_518230();                                                        // 0x518230  (from unit_5c04d8.cpp)
    void Func_5188d0();                                                        // 0x5188d0  (from unit_5c04d8.cpp)
    __declspec(noinline) void Func_5ca000();                                   // 0x5ca000  (from unit_5c04d8.cpp)
    __declspec(noinline) void Func_5ca030(FILE* f);                            // 0x5ca030 reads the cutscene camera splines into field_960
    __declspec(noinline) void Func_5171e0();                                   // 0x5171e0  (from unit_627771.cpp)
    bool Func_518770();                                                        // 0x518770  (from unit_627771.cpp)
    short Func_518740(short a0, short a1, short a2);                           // 0x518740 camera mode  (from TaskSimplePlayerOnFoot.cpp)
    void Func_5192b0(CVector* v);                                              // 0x5192b0 aim target  (from TaskSimplePlayerOnFoot.cpp)
    char Func_519690(CEntity* e);                                              // 0x519690  (from unit_40ff50.cpp)
    bool IsSphereVisibleM(CVector* c, float r, void* m);                       // 0x421df0 (own name: overloads with two addresses resolve to neither)  (from CarCtrl.cpp)
    bool IsSphereVisible(CVector* c, float r);                                 // 0x421f00  (from CarCtrl.cpp)
    bool Func_74d2b0(CVector* c, float r);                                     // 0x74d2b0 0x421df0 with the matrix at +0xa4c
    int Func_5175b0();                                                         // 0x5175b0  (from CarCtrl.cpp)
    __declspec(noinline) void Func_5186d0(int a, int b, int c, int d, int e);  // 0x5186d0  (from unit_443e60.cpp)
    void SetCameraDirectlyBehindForFollowPed();                                // 0x518480  (from TheScripts.cpp)
    __declspec(noinline) void Func_518640(void* pos, void* zero);              // 0x518640  (from unit_49f47b.cpp)
    void Func_518f70(void* entity, short mode, unsigned short a2, int a3);     // 0x518f70  (from unit_49f47b.cpp)
    char Get_Just_Switched_Status();                                           // 0x517520  (from AEAudioHardware.cpp)
    void Func_516990();                                                        // 0x516990  (from unit_5154c2.cpp)
    void Func_516a80(char* veh);                                               // 0x516a80  (from unit_5154c2.cpp)
    __declspec(noinline) void Func_5195f0(char* veh);                          // 0x5195f0  (from unit_516ff4.cpp)
    static void Func_5146d0(bool a, float x, float y, float z); // 0x5146d0 cdecl, no this (was CThis_444e10_5146d0)
    void StopPoliceScanner(int a); // 0x513620 (this unused; was CThis_444e10_513620)
    void Func_5b1db0();                                                        // 0x5b1db0  (from unit_5483f0.cpp)
    void Func_518060();                                                        // 0x518060  (from unit_5483f0.cpp)
    __declspec(noinline) void Func_518710(int a);                              // 0x518710  (from unit_5483f0.cpp)
    float Func_5173f0();                                                       // 0x5173f0  (from unit_560fe0.cpp)
    float Func_521af0(int a);                                                  // 0x521af0  (from unit_560fe0.cpp)
    __declspec(noinline) char Func_5174f0();                                   // 0x5174f0  (from unit_586ad0.cpp)
    __declspec(noinline) float Func_5176a0();                                  // 0x5176a0
    __declspec(noinline) void Func_518900(short a0);                           // 0x518900
    __declspec(noinline) void Func_518a10();                                   // 0x518a10
    __declspec(noinline) char Func_518a30(char a0);                            // 0x518a30
    __declspec(noinline) void Func_51a9c0();                                   // 0x51a9c0 scales the five settings at +0x18..+0x28 by random factors (the receiver is the 0x9c-byte settings record at 0xbfd238 that 0x51aaf0 fills)
    __declspec(noinline) void Func_51aaf0();                                // 0x51aaf0 the defaults of the camera settings
    __declspec(noinline) void Func_522b20(int a0);                             // 0x522b20
    __declspec(noinline) void Func_518720(float a0);                           // 0x518720  (from unit_5c04d8.cpp)
    __declspec(noinline) void Func_521860();                                   // 0x521860  (from unit_5c04d8.cpp)
    CVector* Func_517570();                                                    // 0x517570 (camera position)  (from CopPed.cpp)
    CVector* GetForward(CVector* out);                                         // 0x41dbf0 the forward vector  (from Automobile.cpp)
    bool Func_5175f0();                                                        // 0x5175f0  (from Automobile.cpp)
    void AddShakeSimple(float dur, int a, float target);                          // 0x519a60  (from TheScripts.cpp)
    void Func_517c50(bool on, float x, float y, float z, float w, CMatrix* m); // 0x517c50  (from unit_74c880.cpp)
    void Func_5187b0(float a, float b, int c);                                 // 0x5187b0  (from TheScripts.cpp)
    void Func_5180a0();                                                        // 0x5180a0  (from TheScripts.cpp)
    void Func_5188c0();                                                        // 0x5188c0  (from TheScripts.cpp)
    void Func_519060(CVector* v, short a, int mode);                           // 0x519060  (from TheScripts.cpp)
    int Func_47a110(); // 0x47a110 the time is not past field_c60
    int Func_47a150(); // 0x47a150 the time is not past field_cc0
    void Func_4681f0(char a0); // 0x4681f0 field_cf0 = a0
    void Func_468390(char a0); // 0x468390 field_2a = a0 unless it is 57 or 58
    void Func_479df0(char a0); // 0x479df0 field_cef = a0
    void Func_479e00(char a0); // 0x479e00 field_cee = a0
    void Func_479e10(char a0); // 0x479e10 field_ced = a0
    unsigned int Func_521880(float range, CVector at, float* start, float* end);         // 0x521880 (ecx = 0xbfc448 at every caller; the aim line)
    bool Func_52bac0(unsigned int action);                                                                 // 0x52bac0 (ecx = the camera at 0x53474b..; reads +0x958 and the player ped)
    char pad_18[0x1a - 0x18];
    unsigned char m_bCamDirectlyBehind; // +0x1a (the camera's flags, set by the look-back / aim modes)
    unsigned char m_bCamDirectlyInFront; // +0x1b
    char pad_1c;
    unsigned char m_bCutsceneFinished; // +0x1d
    char pad_1e[0x26 - 0x1e];
    unsigned char m_bPlayerIsInGarage; // +0x26
    char pad_27;
    unsigned char m_bJustCameOutOfGarage; // +0x28
    char pad_29;
    unsigned char m_bJust_Switched; // +0x2a set on a cut (heading jump, mode change), cleared each frame
    char pad_2b[0x31 - 0x2b];
    unsigned char m_bUseNearClipScript; // +0x31
    char pad_32[0x36 - 0x32];
    unsigned char m_bUseSpecialFovTrain; // +0x36 the fov override flag (field_130 is that fov)
    char pad_37;
    unsigned char m_bUseScriptZoomValuePed; // +0x38
    unsigned char m_bUseScriptZoomValueCar; // +0x39 (0x518960 sets it; gta-reversed name)
    unsigned char m_bWaitForInterpolToFinish; // +0x3a
    char pad_3b[0x43 - 0x3b];
    unsigned char m_bCooperativeCamMode; // +0x43
    unsigned char m_bAllowShootingWith2PlayersInCar; // +0x44
    char pad_45[0x4e - 0x45];
    unsigned char m_bGarageFixedCamPositionSet; // +0x4e
    unsigned char m_bDoingSpecialInterp; // +0x4f
    char pad_50[1];
    unsigned char m_bFading; // +0x51
    char pad_52[1];
    unsigned char m_bMusicFadedOut; // +0x53
    char pad_54[0x55 - 0x54];
    unsigned char m_bFadeTargetIsSplashScreen; // +0x55
    char pad_56[0x58 - 0x56];
    unsigned char m_bTransitionState; // +0x58 blending between the sub-cameras (start +0x78, length +0x7c)
    unsigned char m_nActiveCam; // +0x59 the active sub-camera (0 or 1)
    char pad_5a[0x84 - 0x5a];
    int m_nBlurBlue; // +0x84
    int m_nBlurGreen; // +0x88
    int m_nBlurRed; // +0x8c
    int m_nBlurAlpha; // +0x90
    char pad_94[0xa0 - 0x94];
    int m_nMotionBlur; // +0xa0
    int m_nMotionBlurAddAlpha; // +0xa4
    char pad_a8[0xb0 - 0xa8];
    int field_b0; // +0xb0 the mode argument of 0x5190d0 (TakeControlAttachToEntity: skipped when it is 2 and this is already 1)
    char pad_b4[0xc4 - 0xb4];
    float m_fCarZoomValueScript; // +0xc4 (0x518960 stores a table value; gta-reversed name)
    char pad_c8[0xd8 - 0xc8];
    float m_fPedZoomValueScript; // +0xd8
    char pad_dc[0x118 - 0xdc];
    float m_fStartingBetaForInterPol; // +0x118
    float m_fStartingAlphaForInterPol; // +0x11c
    int m_fPedOrientForBehindOrInFront;   // +0x120
    char pad_124[0x130 - 0x124];
    float m_fFovForTrain; // +0x130 the overridden fov (when field_36 is 1)
    char pad_134[0x138 - 0x134];
    float m_fNearClipScript; // +0x138
    char pad_13c[0x140 - 0x13c];
    float m_fPositionAlongSpline; // +0x140
    char pad_144[0x174 - 0x144];
    CCam m_cams[3]; // +0x174 (0x238 bytes each)
    union {
        char pad_81c[0x830 - 0x81c];
        void* field_81c; // +0x81c a garage the camera is in (cast to the garage record, 0x536..)
    };
    short field_830; // +0x830
    char pad_832[2];
    float field_834; // +0x834
    short field_838; // +0x838
    short field_83a; // +0x83a
    char pad_83c[0x854 - 0x83c];
    CVector field_854; // +0x854 (0x5192b0)
    CVector field_860; // +0x860
    CVector field_86c; // +0x86c (0x518640)
    CVector field_878; // +0x878 (0x518640)
    CVector field_884; // +0x884 (0x518450)
    char pad_890[0x908 - 0x890];
    CVector field_908; // +0x908 (0x517570)
    char pad_914[0x938 - 0x914];
    CVector field_938; // +0x938 TakeControlAttachToEntity (0x5190d0): the offset argument
    CVector field_944; // +0x944 the look-at argument
    float field_950;   // +0x950 the float argument
    void* field_954; // +0x954 the RenderWare camera (0x518880)
    char* field_958; // +0x958 the followed entity (a registered reference)
    char* field_95c; // +0x95c a registered reference (0x5190d0: the vehicle, or the player's ped)
    CCamElem4_960 field_960[4]; // +0x960
    char pad_970;
    unsigned char field_971; // +0x971
    char pad_972[2];
    CCamMatrix field_974; // +0x974 (the placeable's matrix; written each frame by 0x5397c0)
    CCamMatrix field_9bc; // +0x9bc (six separate members: the ctors are unrolled)
    CCamMatrix field_a04; // +0xa04 (attached to the rw camera's frame, 0x518880)
    CCamMatrix field_a4c; // +0xa4c the inverse of +0x974 (0x521f00)
    CCamMatrix field_a94; // +0xa94
    CCamMatrix field_adc; // +0xadc
    union {
        char pad_b24[0xc30 - 0xb24];
        CVector m_avecFrustumNormals[4]; // +0xb24 gta-reversed (paired by offset: then the world normals +0xb54, mirror +0xb84, offsets +0xbb4 / +0xbc4, as 0x521d00 lays them out)
    };
    short field_c30; // +0xc30
    char pad_c32[0xc38 - 0xc32];
    unsigned short field_c38; // +0xc38 0x5190d0 sets 0x2f
    char pad_c3a[2];
    unsigned short field_c3c; // +0xc3c the unsigned short argument of 0x5190d0
    char pad_c3e[0xc48 - 0xc3e];
    int field_c48;      // +0xc48 the number of entries in the list at +0xc4c
    void* field_c4c[2]; // +0xc4c entity list: two slots before field_c54, indexed by field_c48
    float field_c54;    // +0xc54
    float field_c58;    // +0xc58
    float field_c5c; // +0xc5c start time of the vector blend 0x5199e0 (0x519b00 sets -1)
    float field_c60; // +0xc60 end time of that blend: now + dur (0x5199e0), compared with the time by 0x47a110
    CVector field_c64; // +0xc64 blend start (0x5199e0)
    CVector field_c70; // +0xc70 blend end
    unsigned char field_c7c; // +0xc7c eased blend (sine) when set
    char pad_c7d[3];
    CVector field_c80; // +0xc80 the blended vector (0x519b80)
    unsigned char field_c8c; // +0xc8c blend 0x519b80 has run
    char pad_c8d[3];
    float field_c90; // +0xc90 (0x519a60 target)
    float field_c94; // +0xc94 start time (0x519a60)
    float field_c98; // +0xc98 end time (0x519a60)
    char pad_c9c[4];
    int field_ca0; // +0xca0
    float field_ca4; // +0xca4 start time of the blend 0x519da0 (0x519b00 sets -1)
    float field_ca8; // +0xca8 its end time
    float field_cac; // +0xcac
    float field_cb0; // +0xcb0
    unsigned char field_cb4; // +0xcb4
    unsigned char field_cb5; // +0xcb5
    char pad_cb6[6];
    float field_cbc; // +0xcbc start time of the vector blend 0x519960
    float field_cc0; // +0xcc0 end time of that blend: now + dur (0x519960), compared with the time by 0x47a150
    CVector field_cc4; // +0xcc4 blend start (0x519960)
    CVector field_cd0; // +0xcd0 blend end
    unsigned char field_cdc; // +0xcdc eased blend (sine) when set
    char pad_cdd[3];
    CVector field_ce0; // +0xce0 the blended vector (0x519c90)
    unsigned char field_cec; // +0xcec blend 0x519c90 has run
    unsigned char field_ced; // +0xced
    unsigned char field_cee; // +0xcee
    unsigned char field_cef; // +0xcef
    unsigned char field_cf0; // +0xcf0
    char pad_cf1[3];
    CCamElem16_cf4 field_cf4[5]; // +0xcf4 (the object is at least 0xd58 bytes)
    unsigned char field_d44;     // +0xd44 per-model vehicle settings filled (0x516990)
    float field_d48;             // +0xd48 current entry (0x516a80)
    float field_d4c;             // +0xd4c
    float field_d50;             // +0xd50
    int field_d54;               // +0xd54 model of the current entry
};

// A 0x94-byte entry of the camera shake table at 0xbfc0c0 (5 entries, indexed by CCamera +0xca0).
// Name from behaviour (no RTTI/string): 0x51a240 integrates three angles with random pushes towards 0
// and builds a rotation matrix from them; 0x523520 turns the active camera's front/up by it.
// Layout from 0x51a180, 0x51a240, 0x524370, 0x523520 (SetEntry): +0 angles, +0xc their limits, +0x18 random
// push range, +0x24 angular speed, +0x30 damping, +0x3c a CMatrix (0x5247a0 clears its +0x40/+0x44),
// +0x84/+0x88 push scale range, +0x8c kick period, +0x90 kick size.
struct CCamShakeEntry_94 {
    float field_0, field_4, field_8;         // +0x0 angles
    float field_c, field_10, field_14;       // +0xc limits
    float field_18, field_1c, field_20;      // +0x18 random push range
    float field_24, field_28, field_2c;      // +0x24 angular speed
    float field_30, field_34, field_38;      // +0x30 damping
    char field_3c[0x48];                     // +0x3c CMatrix (kept as bytes)
    float field_84;                          // +0x84
    float field_88;                          // +0x88
    int field_8c;                            // +0x8c
    float field_90;                          // +0x90
    CCamShakeEntry_94* Func_5247a0();        // 0x5247a0
    void Func_524370();                      // 0x524370 sets the defaults
    __declspec(noinline) void Func_51a180(); // 0x51a180 clears the angles, picks the speed at random
    void Func_51a240(float t);               // 0x51a240
};
typedef char CCamShakeEntry_94_size_check[sizeof(CCamShakeEntry_94) == 0x94 || sizeof(void*) != 4 ? 1 : -1];
// One 0x18-byte record of the camera zoom table at 0x93ef60 (selected by 0x519310 / 0x519420 / 0x519470;
// used by the camera's sphere sweep 0x52d7c0 and near clip 0x519340). Name inferred from that behaviour.
struct CCamZoomRecord {
    float field_0;  // +0x0 scales the swept sphere's radius
    float field_4;  // +0x4 upper limit of that radius
    float field_8;  // +0x8
    float field_c;  // +0xc compared with the kept fraction
    float field_10; // +0x10 near clip distance
    float field_14; // +0x14 times the time step
};
typedef char CCamZoomRecord_size_check[sizeof(CCamZoomRecord) == 0x18 || sizeof(void*) != 4 ? 1 : -1];
extern CCamZoomRecord g_93ef60[];  // 0x93ef60
extern CCamZoomRecord* g_bfc444;   // 0xbfc444 the current record of the table at 0x93ef60 (0x519420)
extern CCamera gCamera; // 0xbfc448
