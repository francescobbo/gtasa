#pragma once
#include "Rect.h"
#include "Pool.h"
struct CVector;
class CEntryExit;
class CPed;
extern ObjectPool<CEntryExit>* gEntryExits; // 0x9e22b0 the pool of 400 entry/exits (0x3c bytes, made by 0x4423b0); their quad tree: gEntryExitTree (QuadTreeNode.h)
// CEntryExit: shared class of the units' copies CEntryExit_440, CEntryExit_443, CEntryExit_445 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CEntryExit {
public:
    bool IsInArea(const CVector* p);    // 0x440e50  (from EntryExitManager.cpp)
    void Func_441440(CVector* pos);     // 0x441440  (from EntryExitManager.cpp)
    char* GetEntryExitToDisplayNameOf();                // 0x441080  (from EntryExitManager.cpp) returns the text key (char*, the asm's pointer) (gta-reversed, by behaviour)
    void RequestObjectsInFrustum();                 // 0x4410c0 (gta-reversed, by behaviour)
    void Func_4412c0(float* pos);       // 0x4412c0
    void RequestAmbientPeds();                 // 0x441110 (gta-reversed, by behaviour)
    bool TransitionStarted(CPed* ped); // 0x442b40  (from EntryExitManager.cpp)
    bool TransitionFinished(CPed* ped); // 0x443080  (from EntryExitManager.cpp)
    unsigned short Func_440a40(unsigned short a0); // 0x440a40 flags |= a0 (returns a0)
    void Func_440b20(char a0); // 0x440b20 stores a byte at +0x2f (by neighbour: 0x440a40 / 0x440a50 are CEntryExit methods; the byte is inside m_ExitAngle's slot)
    void Func_440a50(CVector* out); // 0x440a50 centre of the entrance rect, entrance z (gta-reversed GetPositionRelativeToOutsideWorld: same behaviour)
    char m_Name[8];       // +0x0 gta-reversed m_Name (0x441080 tests byte 0 and returns the object as the text key)
    CRect m_entranceRect; // +0x8 (0x440a50 reads the four sides; layout as gta-reversed m_EntranceRect)
    float m_entranceZ;    // +0x18 (0x440a50)
    float m_rotation;     // +0x1c the rect's rotation about Z (IsInArea: SetRotateZ about the centre; 0 = not rotated)
    float m_ExitPos[3];   // +0x20 gta-reversed (paired by offset: scripts 0x94c read it)
    float m_ExitAngle;    // +0x2c in degrees
    unsigned short m_Flags; // +0x30 (saved by 0x5f16e0) (gta-reversed, by use; the code tests it unsigned)
    char field_32;  // +0x32 (tested by 0x5f00b0)
    unsigned char m_SkyColor; // +0x33 gta-reversed (scripts 0x8ad: 0 = none, else 0x5788f0 is given it minus 1)
    unsigned char m_TimeOn;   // +0x34 gta-reversed m_TimeOn (0x442b40 tests it with m_TimeOff via GetIsTimeInRange)
    unsigned char m_TimeOff;  // +0x35 gta-reversed m_TimeOff
    char field_36;            // +0x36 (Func_4412c0 reads it; gta-reversed m_NumberOfPeds at +0x36)
    char pad_37;              // +0x37
    CEntryExit* m_link; // +0x38 (0x5f00b0 tests the linked one's +0x32 when set)
};
typedef char CEntryExit_size_check[sizeof(CEntryExit) == 0x3c || sizeof(void*) != 4 ? 1 : -1]; // 0x3c-byte pool slots (0x5f00b0)
