#pragma once
// Declarations of Glass.cpp's free functions that other units call.
class CObject;
class CEntity;
struct CVector;

bool IsGlassModel(CEntity* e); // 0x46f6c0 (ScriptBrainsAndTaskHelpers.cpp)

void WindowRespondsToSoftCollision(CObject* o, float impulse);                                       // 0x738a10 the break sound of a hard hit
void WindowRespondsToCollision(CObject* o, float force, CVector speed, CVector centre, int limit); // 0x739910 a glass object broken into pieces

// Defined in Glass.cpp
class CPhysical;
void CarWindscreenShatters(CPhysical* veh, int unused); // 0x739f50

class CGlass {
public:
    static void BreakGlassPhysically(float x, float y, float z, float r); // 0x73aa80 every glass object a sphere touches is hit
};

// declared for the units that call them (tools/declhome.py --move)
class CFallingGlassPane;
extern int gNumVerts_cd20b8;        // 0xcd20b8
extern int gNumIndices_cd20bc;      // 0xcd20bc
extern int gNumVerts_cd20c0;   // 0xcd20c0
extern int gNumIndices_cd20c4; // 0xcd20c4
extern float gCentersWithTriangle[10];                                   // 0xcd20c8
extern char gGridRefNames_cd3530[100][0x20]; // 0xcd3530 (100, see line 266)
unsigned char Func_738760(const CVector* n);                             // 0x738760
void Func_738840();                                                      // 0x738840
void Func_7388d0();                                                      // 0x7388d0
void Func_739e30(CObject* o, CVector pos);                                                    // 0x739e30
void Func_73a930();            // 0x73a930
void InitLights();                         // 0x738350
void LoadGridRefs();                            // 0x73b050
void UpdatePieces();                             // 0x738ba0
void WasGlassHitByBullet(CObject* o, CVector centre); // 0x739d60

// declared for the units that call them (tools/declhome.py --move)
CFallingGlassPane* Func_738710();                                        // 0x738710
