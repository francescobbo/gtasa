#pragma once
// CBike (split out of Placeable.h). Conventions: see Placeable.h.
#include "Vehicle.h"
#include "ColPoint.h"

class CBike : public CVehicle { // vtable 0x8bc76c
public:
    static void operator delete(void* bike) { VehicleDelete_71d2e0(bike); }
    virtual ~CBike();
    void Func_6e5500(int* flags); // 0x6e5500 drag on loose surfaces (unit_6e3ee0.cpp)
    virtual void SetModelIndex(int id); // 0x6e71a0
    virtual void ProcessControl(); // 0x6e7b10 (name from behaviour)
    virtual void Teleport(float x, float y, float z, char a3); // 0x6ebac0 (name from behaviour)
    virtual void PreRender(); // 0x6ebbd0 (name from behaviour)
    virtual void Render(); // 0x6eca70 (name from behaviour)
    virtual int ProcessEntityCollision(int a0, int a1); // 0x6ecb00 (returns a count of col points, see 0x55de60) (name from behaviour)
    virtual void Vfunc23(int a0); // 0x6e4d40
    virtual void Vfunc24(int a0); // 0x6ecef0
    virtual void Vfunc25(int a0, int a1); // 0x6e40f0
    virtual bool Vfunc26(int a0); // 0x6e4140
    virtual void Vfunc28(int a0, int a1, int a2, int a3, int a4); // 0x6e4010
    virtual bool Vfunc31(int a0); // 0x6e4060
    virtual bool Vfunc32(int a0); // 0x6e4020
    virtual bool Vfunc33(int a0); // 0x6e4070
    virtual bool Vfunc34(int a0); // 0x6e4030
    virtual bool Vfunc35(int a0); // 0x6e4080
    virtual bool Vfunc36(int a0); // 0x6e4040
    virtual bool Vfunc37(int a0); // 0x6e4090
    virtual bool Vfunc38(int a0); // 0x6e4050
    virtual void Vfunc40(int a0); // 0x6e4ec0
    virtual void Vfunc41(int a0, int a1); // 0x6ed600
    virtual bool Vfunc43(int a0); // 0x6e4f10
    virtual bool Vfunc44(int a0, int a1); // 0x6ed710
    virtual bool Vfunc45(int a0, int a1); // 0x6e5aa0
    virtual void Vfunc46(int a0, int a1); // 0x6ee060
    virtual void* Vfunc47(); // 0x6e4000
    virtual void Vfunc48(); // 0x6e7210
    virtual void Vfunc50(); // 0x6e5810
    virtual void Vfunc51(); // 0x6e5830
    virtual void Vfunc52(); // 0x6e5090
    virtual float Vfunc53(); // 0x6e3ff0
    virtual void Vfunc54(); // 0x6e5840
    virtual int Vfunc55(); // 0x6e3fe0
    virtual void Vfunc56(int a0, int a1, int a2, int a3, int a4, int a5); // 0x6e7780
    virtual float Vfunc63(int a0); // 0x6e7100
    virtual bool Vfunc66(int* flags); // 0x6eb3b0
    void UpdateHorn(); // 0x6e5900 Vfunc54 when +0x3db & 3
    void UpdateLeanMatrix(); // 0x6e5920  (from unit_6eb39e.cpp)
    void RenderWithDirt(); // 0x70ad10  (from unit_6eb39e.cpp)
    void RenderLights(int mode, CMatrix* matrix, char mask); // 0x71b1b0  (from unit_6eb39e.cpp)
    void Func_70b320(); // 0x70b320  (from unit_6e3ee0.cpp)
    void BikeSetup(); // 0x6edb00  (from unit_427520.cpp)
    CVector GetDoorPosition_6ede90(CVector offset, CVector seat); // 0x6ede90  (from unit_6749a5.cpp)
    char* GetColModel(); // 0x545010 bounding box min +0, max +0xc  (from unit_6eb39e.cpp)
    void UpdateHornTimer(); // 0x6e4720  (from unit_6ee540.cpp)
    void Func_70d7d0(int a0);         // 0x70d7d0  (from unit_6cfae0.cpp)
    void Func_715e30(void* flyingHandling, float* a, int b, int c); // 0x715e30  (from unit_6cfae0.cpp)
    void Func_719ed0(int a0, int a1); // 0x719ed0  (from unit_6cfae0.cpp)
    void Func_71a2c0(int a0, int a1); // 0x71a2c0  (from unit_6cfae0.cpp)
    void Func_71ab90(int a0);         // 0x71ab90  (from unit_6cfae0.cpp)
    void Func_75bf90(int a0);         // 0x75bf90  (from unit_6cfae0.cpp)
    bool Func_71ada0(int index, CMatrix* matrix, bool right, bool disabled); // 0x71ada0  (from unit_70ad60.cpp)
    void Func_71b7b0(CMatrix* matrix, bool right); // 0x71b7b0  (from unit_70ad60.cpp)
    void Func_71b9c0(CMatrix* matrix); // 0x71b9c0  (from unit_70ad60.cpp)
    void Func_71bb30(CMatrix* matrix, unsigned char mode, bool left, bool right); // 0x71bb30  (from unit_70ad60.cpp)
    bool Func_71bb90(int index, CMatrix* matrix, bool right, bool disabled, unsigned mode, bool lights); // 0x71bb90  (from unit_70ad60.cpp)
    void Func_71be90(CMatrix* matrix, unsigned mode); // 0x71be90  (from unit_70ad60.cpp)
    char pad_5a0[0x5c8 - 0x5a0];
    unsigned char field_5c8;     // +0x5c8
    char pad_5c9[0x614 - 0x5c9];
    unsigned char m_bikeFlags;   // +0x614
    char pad_615[3];
    CVector m_groundNormal;      // +0x618 average of active suspension contacts
    CVector m_leanAxis;          // +0x624
    CVector m_previousMoveSpeed; // +0x630
    float* m_bikeHandling;       // +0x63c
    char pad_640[4];
    float m_leanInput;           // +0x644
    float m_leanAngle;           // +0x648
    float m_leanTarget;          // +0x64c
    char pad_650[0x65c - 0x650];
    unsigned char m_wheelStatus[2]; // +0x65c front, rear
    char pad_65e[2];
    CColPoint m_wheelColPoints[4]; // +0x660 one per suspension line
    float m_suspensionCompression[4]; // +0x710
    float m_previousCompression[4];   // +0x720
    float m_contactTime[4];           // +0x730
    char pad_740[4];
    int m_wheelSurface[2];       // +0x744 surface group returned by 0x576dd0
    char pad_74c[2];
    unsigned char field_74e[2];  // +0x74e set for surface group 2
    float m_wheelRotation[2];    // +0x750
    float m_wheelSpeed[2];       // +0x758
    char pad_760[0x770 - 0x760];
    float m_springLength[4];     // +0x770
    float m_lineLength[4];       // +0x780
    char pad_790[4];
    float m_gripScale;           // +0x794
    char pad_798[0x7a8 - 0x798];
    short field_7a8;             // +0x7a8 enables the burnout path
    char pad_7aa[2];
    float m_burnout;             // +0x7ac
    float field_7b0;             // +0x7b0
    char pad_7b4[2];
    unsigned char field_7b6;     // +0x7b6 player rider state
    char pad_7b7[5];
    float m_fireTimer;           // +0x7bc
    CEntity* field_7c0[4];       // +0x7c0 contact entity for each suspension line
    CVector m_contactOffsets[4]; // +0x7d0 point relative to the contact entity
    CEntity* m_fireDamageEntity; // +0x800 registered by 0x6e7780 when collision damage starts a fire
    unsigned char field_804;     // +0x804 number of active suspension lines
    unsigned char m_rearWheelContact; // +0x805
    unsigned char m_previousRearWheelContact; // +0x806
    char pad_807[5];
    int m_wheelState[2];         // +0x80c front, rear
};
// CBmx's first member, its hop charge, starts at +0x814.
typedef char CBike_size_check[sizeof(CBike) == 0x814 ? 1 : -1];
