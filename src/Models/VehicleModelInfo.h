#pragma once
#include "Vector.h"
#include "Quaternion.h"
#include "BaseModelInfo.h"
#include "Pool.h"
// The model's vehicle structure (pool at 0xbc5bbc, element size 0x314; gta-reversed CVehicleStructure):
// 15 dummy positions, 18 upgrade slots (0x20 each, parent -1 at +0x1c), extra atomics +0x2f4.., counts.
struct CVehicleStructure {
    CVehicleStructure();                            // 0x4d30c0
    ~CVehicleStructure();                           // 0x4d1620 (Models/VehicleTextures.cpp; ??_G 0x4d3be0)
    static void operator delete(void* p);           // 0x4d38b0 back to the pool at 0xbc5bbc
    CVector m_avDummyPos[15];                       // +0x0 (7: engine)
    struct Upgrade {
        Upgrade();                                  // 0x4d1600 empty: the original's array ctor helper (0x8541ce) calls it
        ~Upgrade();                                 // 0x4d1610 empty: the array dtor helper (0x8542a3) calls it
        CVector position;                           // +0x0 translation
        CQuaternion rotation;                       // +0xc rotation quaternion (0x70d6c0 Get()s it into the atomic's frame matrix)
        int parent;                                 // +0x1c frame hierarchy id, -1 when unused
    } upgrades[18];                                 // +0xb4
    void* extras[6];                                // +0x2f4 the atomics taken out as extras
    char numExtras;                                 // +0x30c
    char pad_30d[3];
    int field_310;                                  // +0x310 flag word: bit N tested by CVehicleModelInfo::Func_6ce0f0 (asm 0x6ce0f0)
};
typedef char CVehicleStructure_size_check[sizeof(CVehicleStructure) == 0x314 || sizeof(void*) != 4 ? 1 : -1];

// The pool of vehicle structures as 0x5d2f90 builds it (the second argument, the pool's name, is not used).
struct CVehicleStructurePool : ObjectPool<CVehicleStructure> {
    CVehicleStructurePool(int count, int unused); // 0x5d2f90
};

// CVehicleModelInfo (RTTI, vtable 0x8a6174, store element 0x308 bytes in Models/ModelInfoClasses.cpp). Field names:
// gta-reversed, paired by offset and checked against the code that uses them; field_<off> where open.
class CVehicleModelInfo : public CClumpModelInfo {
public:
    CVehicleModelInfo();                                 // 0x4d1810
    virtual ~CVehicleModelInfo() {}                      // 0x4cf980 out-of-line copy (Models/ModelInfoClasses.cpp, store array dtor); scalar deleting dtor 0x4d3170
    // virtual overrides (RTTI slots; the others are inherited)
    char GetModelType();                             // 0x4d18d0 (6)
    int GetAnimFileIndex();                              // 0x4d18e0
    void Init();                                         // 0x4d18a0
    void DeleteRwObject();                               // 0x4d3c30
    void ConvertAnimFileIndex();                         // 0x4d1950
    void SetAnimFile(const char* a0);                            // 0x4d18f0
    void SetClump(RpClump* clump);                            // 0x4d38f0
    RwObject* CreateInstance();                              // 0x4d39f0 CreateInstance with the chosen extras
    // other methods
    void SetEnvMapCoeff(float coeff);                    // 0x4d3b80 (name from gta-reversed; was the view CVehicleModelLighting_4d3)
    void AddRemap(short txd);                          // 0x4d29b0
    void SetupPipelinesAndMirror();
    void SetupComponents_4d31e0();                       // 0x4d31e0
    void SetupMaterials_4d2ed0();                        // 0x4d2ed0
    void SetComponentFlags_4d1f10(void* frame, unsigned f); // 0x4d1f10
    char* GetCustomCarPlateText();                       // 0x4d2c60 the 8-char plate text at +0x28, 0 when empty (name from gta-reversed)
    RpClump* Func_4d1e10();                              // 0x4d1e10 (m_pRwObject is the clump; returns the clump)
    void GetWheelPosn(int i, CVector* out, bool local);   // 0x4d2040 the position of wheel i (the model's, or the world's)
    int ChooseComponent();                                   // 0x4d2360 (gta-reversed, by behaviour)
    int ChooseSecondComponent();                                   // 0x4d2440 (gta-reversed, by behaviour)
    void ChooseVehicleColour(char* c1, char* c2, char* c3, char* c4, int inc); // 0x4d2800 the next colour set, stepping by inc (name from gta-reversed)
    void SetColours(unsigned char a, unsigned char b, unsigned char c, unsigned char d); // 0x4d27b0 (from Object.cpp)
    void SetCustomCarPlateText(const char* name);        // 0x4d2c70 (name from gta-reversed)
    bool GetFramePos(CVector* out, int id);       // 0x4d20f0
    bool IsUpgradeAvailable_4d2530(int i);               // 0x4d2530
    int GetNumRemaps();                                  // 0x4d2990 the remap txds before the first -1 (at most 4; name from gta-reversed)
    void SetupPlate_4d37b0();                            // 0x4d37b0
    CVector* GetDummyPos(int i);                              // 0x548ae0 &m_pVehicleStruct->m_avDummyPos[i] (returned as an int)
    char Func_6ce0f0(int a0);                            // 0x6ce0f0 bit a0 of m_pVehicleStruct->field_310 (from Entity/Vehicle/AutomobileHydraulics.cpp)
    float GetWheelSize(bool front);                       // 0x6ce0b0 front ? m_fWheelSizeFront : m_fWheelSizeRear (from Entity/Vehicle/AutomobileHydraulics.cpp)
    void IncreaseNumTimesUsed();                                  // 0x422310 field_50 = min(field_50 + 1, 120) (Entity/Ped/MentalState.cpp)
    void Func_5cdbe0(int v);                             // 0x5cdbe0 sets m_nVehicleType (src/Collision/ColAccel.cpp)
    void Func_5cdbf0(short wheelModel, float front, float rear); // 0x5cdbf0 sets m_fWheelSizeFront, field_48, m_fWheelSizeRear
    void Func_5cdc30(short v);                           // 0x5cdc30 sets m_nHandlingId
    void Func_5cdc40(char v);                            // 0x5cdc40 sets m_nVehicleClass
    void Func_5cdc50(short v);                           // 0x5cdc50 sets field_52
    void Func_5cdc60(char v);                            // 0x5cdc60 sets field_4e
    void Func_5cdc70(int v);                             // 0x5cdc70 sets field_54
    void Func_5cdc80(int i, short v);                    // 0x5cdc80 sets field_2d6[i]
    void Func_5cdca0(char v);                            // 0x5cdca0 sets field_4f
    void SetTypeAndWheelWord(int index, int value);             // 0x4075b0 indexed dword store from +0x3c (Streaming.cpp)
    bool IsBitSet(int bit);                       // 0x407560 bit of field_4e (signed byte at +0x4e, Streaming.cpp)
    void Func_5d7420(float v);                           // 0x5d7420 sets field_228 (GameStartup.cpp)
    void* GetDirtMaterial(int i);                            // 0x5f1800 m_apDirtMaterials[i] (save/SaveGame.cpp)
    void Func_5cdc10(int bikeSteer, float frontSize, float rearSize); // 0x5cdc10 sets +0x58 from the int, then the wheel sizes +0x40 / +0x44 (src/Collision/ColAccel.cpp; no caller found)
    void Func_5cdbc0(char* name);                        // 0x5cdbc0 copies 8 bytes to +0x32 (src/Collision/ColAccel.cpp)

    void* m_pPlateMaterial;                              // +0x24 (gta-reversed; SetClump makes it from the plate, DeleteRwObject clears it)
    char m_szPlateText[8];                               // +0x28 (0 when empty; 0x4d2c60 / 0x4d2c70)
    char pad_30[1];
    unsigned char m_nPlateType;                          // +0x31 (SetClump sets 0xff; the type argument of SetupClumpPlates 0x732e60)
    char m_szGameName[8];                                // +0x32 game name (gta-reversed; copied by 0x5cdbc0, 8 bytes)
    char pad_3a[2];                                      // +0x3a
    union {
        struct {
            int m_nVehicleType;                          // +0x3c gta-reversed eVehicleType (index of the frame table 0x917730); 6 / 8 tested by SetClumpModelInfo 0x767fb0
            union {
                struct {
                    float m_fWheelSizeFront;             // +0x40 gta-reversed
                    float m_fWheelSizeRear;              // +0x44 gta-reversed
                };
                float m_fWheelSize[2];                   // +0x40 CBike and CBmx index front then rear
            };
            short m_nWheelModelIndex;                    // +0x48 set by 0x5cdbf0 together with the wheel sizes (gta-reversed: wheel model index)
            unsigned short m_nHandlingId;                // +0x4a gta-reversed; scripts read its low byte
        };
        int m_typeAndWheelWords[4];                      // +0x3c word view through +0x48 for the store at 0x4075b0
    };
    char m_nNumDoors;                                    // +0x4c gta-reversed (SetupComponents counts the door frames)
    signed char m_nVehicleClass;                         // +0x4d gta-reversed eVehicleClass (read as a signed char)
    char field_4e;                                       // +0x4e set by 0x5cdc60
    char field_4f;                                       // +0x4f set by 0x5cdca0
    char field_50;                                       // +0x50 incremented, capped at 120, by 0x422310
    char pad_51[1];
    short field_52;                                      // +0x52 set by 0x5cdc50
    unsigned field_54;                                   // +0x54 set by 0x5cdc70; the extras rules (ChooseComponent / ChooseSecondComponent)
    float m_fBikeSteerAngle;                             // +0x58 gta-reversed (999.99 until set, Init)
    CVehicleStructure* m_pVehicleStruct;                 // +0x5c gta-reversed
    char pad_60[0x228 - 0x60];
    float field_228;                                     // +0x228 set by 0x5d7420
    char pad_22c[4];
    void* m_apDirtMaterials[32];                         // +0x230 (SetVehicleDirtLevel 0x5f1b40 walks 32 of them; 0x5f1800 reads one)
    unsigned char m_anPrimaryColours[8];                 // +0x2b0 the model's colour sets (gta-reversed names; ChooseVehicleColour)
    unsigned char m_anSecondaryColours[8];               // +0x2b8
    unsigned char m_anTertiaryColours[8];                // +0x2c0
    unsigned char m_anQuaternaryColours[8];              // +0x2c8
    unsigned char m_nNumColorVariations;                 // +0x2d0 gta-reversed
    unsigned char m_nLastColorVariation;                 // +0x2d1
    unsigned char m_nPrimaryColor;                       // +0x2d2 the colours of the last SetColours (SetClump stores -1 dword)
    unsigned char m_nSecondaryColor;                     // +0x2d3
    unsigned char m_nTertiaryColor;                      // +0x2d4
    unsigned char m_nQuaternaryColor;                    // +0x2d5
    short m_anUpgrades[18];                                 // +0x2d6 element set by 0x5cdc80 (18 shorts up to the remaps) (gta-reversed, by use)
    short m_anRemapTxds[4];                              // +0x2fa (AddRemap 0x4d29b0 fills the first -1)
    char pad_302[2];
    union {
        int field_304;                                   // +0x304 the anim block index
        char* m_animFileName;                            // SetAnimFile keeps a copy of the name here until ConvertAnimFileIndex
    };
};
typedef char CVehicleModelInfo_size_check[sizeof(CVehicleModelInfo) == 0x308 || sizeof(void*) != 4 ? 1 : -1]; // vehicle store element (Models/ModelInfoClasses.cpp)

// Defined in VehicleModelInfo.cpp
struct RpAtomic;
struct RwObject;
struct RpMaterial;
struct RwTexture;
class CVehicle;
RpAtomic* SetAtomicRenderByFlags(RpAtomic* atomic, void* data); // 0x4d1a10 RpClump atomic callback
RwObject* SetAtomicFlagCB(RwObject* a0, void* a1); // 0x4d1e90
RwObject* ClearAtomicFlagCB(RwObject* a0, void* a1); // 0x4d1eb0
extern unsigned char gChosenExtras[2]; // 0xbc5b34 the two chosen extras
extern RwTexture* gCurrentVehicleTexture; // 0xbc5bb8
RpMaterial* HasAlphaMaterialCB(RpMaterial* mat, void* data); // 0x4d1a40
void SetupVehicleClumpMaterials(RwObject* clump); // 0x4d2750
RpAtomic* VehicleAtomicNoOp(RpAtomic* atomic, int); // 0x4d2be0 (second argument: callers push 0, never read)
int GetMaxPassengersForModel(int id); // 0x4d2ca0
void SetupEditableMaterials(CVehicle* vehicle); // 0x4d2fe0
int Func_4d2a20(int a0);         // 0x4d2a20
int Func_4d2a30(int a0, int a1); // 0x4d2a30

// declared for the units that call them (tools/declhome.py --move)
struct RwFrame;
extern ObjectPool<CVehicleStructure>* gVehicleStructPool; // 0xbc5bbc: 50 x 0x314
extern short gWheelUpgradeCount_bc5bb0[4];         // 0xbc5bb0
void AddVehicleRemapTxd_4d36b0(const char* txd, int slot); // 0x4d36b0
void AddWheelUpgrade_4d29e0(int cls, short model); // 0x4d29e0
void DeleteVehicleColourTextures();                        // 0x4d2a50
void LoadVehicleExtras();                                 // 0x4d2a60
void RestoreVehicleMaterials(RwObject*);  // 0x4d2780
void ShutdownEnvironmentMaps();                        // 0x4d2ab0
