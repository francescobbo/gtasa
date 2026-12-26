#pragma once
// CCarGenerator: shared class of the units' copies CCarGenerator_547, CCarGenerator_6f4, CCarGenerator_b3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// Layout: the generator table at 0xca8a70 (0x20 each); offsets from CarGenerator.cpp (CCarGenerator_6f4) and the
// methods below, which write the same bytes.
class CCarGenerator {
public:
    void Func_6f40a0();                                                                                                                                                                                                         // 0x6f40a0 sets count to zero
    bool CheckIfWithinRangeOfAnyPlayers();                                  // 0x6f41c0 whether the generator may create its vehicle now
    bool CheckForBlockage(int modelId);                       // 0x6f4650 whether something overlaps the spot; sets flag 1 then
    void DoInternalProcessing();                                  // 0x6f4810 creates the generator's vehicle
    void Process();                                      // 0x6f51a0 creates the vehicle when due and allowed
    void SwitchOn();                                                                                                                                                                       // 0x6f4630
    void SwitchOnWithCount(unsigned short count);                                                                                                                                                                               // 0x481870
    void Func_47f400(char a0);                                                                                                                                                                                                  // 0x47f400 sets bit 3 of m_nFlags (bPlayerHasAlreadyOwnedCar)
    float Func_6f3e60();                                                                                                                                                                                                        // 0x6f3e60 angle byte (+0xa) to radians
    void Func_6f3e80(float a0);                                                                                                                                                                                                 // 0x6f3e80 angle byte (+0xa) from radians
    float Func_6f3ee0();                                                                                                                                                                                                        // 0x6f3ee0 nY * 1/8
    float Func_6f3f00();                                                                                                                                                                                                        // 0x6f3f00 nZ * 1/8
    void Func_6f3f40(float a0);                                                                                                                                                                                                 // 0x6f3f40 nY from a0 * 8
    void Func_6f3f60(float a0);                                                                                                                                                                                                 // 0x6f3f60 nZ from a0 * 8
    void Func_6f40c0(float a0, float a1, float a2, float a3, short a4, short a5, short a6, unsigned char a7, unsigned char a8, unsigned char a9, unsigned short a10, unsigned short a11, unsigned char a12, unsigned char a13); // 0x6f40c0 initialiser
    short m_nModelId;                                                                                                                                                                                                              // +0x0 model
    unsigned char m_nPrimaryColor;                                                                                                                                                                                                      // +0x2 colour 1
    unsigned char m_nSecondaryColor;                                                                                                                                                                                                      // +0x3 colour 2
    short nX;                                                                                                                                                                                                              // +0x4 x (position * 8)
    short nY;                                                                                                                                                                                                              // +0x6 y (position * 8)
    short nZ;                                                                                                                                                                                                              // +0x8 z (position * 8)
    unsigned char m_nAngle;                                                                                                                                                                                                      // +0xa angle
    unsigned char m_nAlarmChance;                                                                                                                                                                                                      // +0xb alarm
    unsigned char m_nDoorLockChance;                                                                                                                                                                                                      // +0xc door lock
    unsigned char m_nFlags;                                                                                                                                                                                                     // +0xd (bit 3 bPlayerHasAlreadyOwnedCar; scripts 0xa17)
    unsigned short m_nMinDelay;                                                                                                                                                                                                     // +0xe min delay
    unsigned short m_nMaxDelay;                                                                                                                                                                                                    // +0x10 max delay
    char pad_12[0x2];
    int m_nNextGenTime;           // +0x14 timer
    short m_nVehicleHandle;         // +0x18 vehicle
    unsigned short count;   // +0x1a
    unsigned char m_nIplId; // +0x1c (saved only when 0 with +0x1d set, 0x5ef520)
    unsigned char m_used; // +0x1d
    char pad_1e[2];
};
typedef char CCarGenerator_size_check[sizeof(CCarGenerator) == 0x20 || sizeof(void*) != 4 ? 1 : -1];
extern CCarGenerator gCarGenerators[500]; // 0xca8a70
// a parked car generator in the first free slot (angle in degrees); its index or -1 (CarGenerator.cpp)
int AddCarGenerator(float x, float y, float z, float angle, int model, short c1, short c2, unsigned char force,
                    unsigned char alarm, unsigned char lock, unsigned short minDelay, unsigned short maxDelay,
                    unsigned char ipl, unsigned char flag2); // 0x6f4420

// declared for the units that call them (tools/declhome.py --move)
extern int gNumCarGenerators;             // 0xca8974
void Func_6f52e0();                             // 0x6f52e0
bool Func_6f52f0();                                                        // 0x6f52f0 (always false; the original passes the vehicle)
void InitCarGenerators();                        // 0x6f45e0
void InitCranes();                        // 0x6f52c0
bool IsThisCarBeingTargettedByAnyCrane(CVehicle* v);  // 0x6f5300
void Process_6f5240();                          // 0x6f5240
void RemoveCarGeneratorsForIpl(unsigned char ipl); // 0x6f4570
extern unsigned gStaticGuard_cac900;
extern CVector gStaticOffs_cac8f4;
