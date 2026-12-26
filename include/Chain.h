#pragma once
// CChain: shared class of the units' copies CChain_5b9, CChain_c09ae0 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is a copy's size check.
#include <stdint.h>
#include "Vector.h"
class CEntity;
class CObject;
// layout from Stats.cpp's copy (CChain_c09ae0) and Object.cpp
class CChain {
public:
    void DropHeldEntity();      // 0x56c140 drops the held entity (+0x318)
    void Func_56c180();                                 // 0x56c180
    void Update();                                 // 0x56da80
    bool Func_56c2a0(CVector p, float r, CVector* out); // 0x56c2a0
    void ResetAndDropHeldEntity();                                 // 0x56c930
    void Func_56c9b0();                                 // 0x56c9b0
    void HoldEntity(CEntity* entity);                  // 0x56cc70
    CVector pos[32];         // +0x0
    CVector speed[32];       // +0x180
    intptr_t id;             // +0x300 the owner's address as a number (SetupChain 0x56d120 compares it)
    float GroundHeight;         // +0x304 (SetupRope stores 0, the ground z of point 0 later)
    float m_RopeLength;         // +0x308 (10 / 50 / 68 / 20 by type)
    float segLength;         // +0x30c
    CEntity* attached;       // +0x310 (registered reference)
    CObject* object;         // +0x314 (0x56c180)
    CEntity* held;           // +0x318 what the hook carries (registered reference)
    float m_fWinchHeight;         // +0x31c 0.9 when attached to a vehicle (type 2), else 0.5;
    unsigned time;           // +0x320 0 or a time (0xc0fd74 based)
    unsigned char count;     // +0x324
    unsigned char type;      // +0x325 0 = unused
    unsigned char m_WinchDisabled; // +0x326 (60 frames after a release, counted down)
    unsigned char flags;     // +0x327 bit 0 set up, bit 2 from the caller
};
typedef char CChain_size_check[sizeof(CChain) == 0x328 || sizeof(void*) != 4 ? 1 : -1];

// Defined in Chain.cpp
struct CVector;
void SetRopeSpeed(intptr_t id, CVector speed); // 0x56bf00 a rope's top speed
extern CChain gChains[8]; // 0xc09ae0
int FindRecord(intptr_t key); // 0x56c110 the index of the chain with this id
int SetupChain(intptr_t id, int type, CVector pos, char timed, unsigned char count, unsigned char flag, CEntity* attached,
               int timeOffset); // 0x56d120 x, y, z passed as a 12-byte CVector by value

// declared for the units that call them (tools/declhome.py --move)
extern unsigned short gModel_93ffbc; // 0x93ffbc
extern unsigned short gModel_93ffc0; // 0x93ffc0
extern unsigned short gModel_93ffc4; // 0x93ffc4
extern unsigned short gLineIndices[70]; // 0x940160
extern char gChainDown;                     // 0xabb9fe
extern char gChainUp;                       // 0xabb9ff
float ColTop_56d(CEntity* e); // 0x56c910 e's col model box top (max z)
bool Func_56c090(CEntity* e);                             // 0x56c090 e is the held entity of a chain
void Func_56cdc0();            // 0x56cdc0
bool GetRopePoint(intptr_t id, float t, CVector* outPos, CVector* outSpeed);              // 0x56bf50 a point along a rope
void ShutdownRopes();                        // 0x56d0b0
extern int gChainControl;                                                                                       // 0xc09ad8 which of the types 4-7 the player controls (1-4)
extern float gChainK0_9401f4;
extern float gChainK1_9401f8;
