#pragma once
// The records the game reads from and writes to files with their 32-bit layout, for a 64-bit build.
//
// The original writes these structs to the save game and to RenderWare streams byte for byte, pointer slots
// included (castlint `pointer-in-file`). The pointer values never cross a save: each loader clears the slot,
// restores it, or rebuilds it from an index or offset that is stored apart (noted per field below). The 32-bit
// build reads and writes the native structs directly (this header changes no byte of it). A 64-bit build widens
// each pointer slot to 8 bytes, so it must read the file into one of these records and copy the fields into the
// native struct, and write the reverse. That load / save step is port code (branch `macos-port`).
//
// Rules for this header: fixed-width types only, no pointers, every field at its 32-bit offset (commented),
// one size check per record that holds on every build. A field named `<name>_slot` is a pointer slot of the
// native struct; the comment says what its loader does with the value from the file.
#include <stdint.h>

#define FILE32_SIZE_CHECK(T, n) typedef char T##_size_check[sizeof(T) == (n) ? 1 : -1]

struct CVector_File32 { // CVector (no pointers: the same on every build; kept here so the records stand alone)
    float x, y, z; // +0x0
};
FILE32_SIZE_CHECK(CVector_File32, 0xc);

// The 4-byte "present" flag in front of a RenderWare plugin's stream data: the writer writes the low 4 bytes of the
// plugin's pointer slot (the extra vertex colours 0x5f2820, the breakable geometry 0x5b38e0), the reader reads them
// back into a pointer slot (0x5f2880 into its geometry argument, 0x5b39c0 into the plugin slot) and tests it for 0.
// A 64-bit build writes 0 or 1 and reads the flag into an integer.
struct PluginPresent_File32 {
    uint32_t present; // +0x0 0 = no data follows
};
FILE32_SIZE_CHECK(PluginPresent_File32, 0x4);

// CMatrix (Matrix.h), as embedded in the save structures
struct CMatrix_File32 {
    CVector_File32 right; // +0x0
    uint32_t field_c;     // +0xc
    CVector_File32 up;    // +0x10
    uint32_t field_1c;    // +0x1c
    CVector_File32 at;    // +0x20
    uint32_t field_2c;    // +0x2c
    CVector_File32 pos;   // +0x30
    uint32_t field_3c;    // +0x3c
    uint32_t m_attached_slot; // +0x40 RwMatrix*: written as it is and never read back: the vehicle's Extract
                              // (0x5ede60) passes the matrix to CMatrix::operator= (0x5b1e10), which copies 0x40 bytes
    int32_t m_ownsAttached;   // +0x44
};
FILE32_SIZE_CHECK(CMatrix_File32, 0x48);

// CVehicleSaveStructure (VehicleSaveStructure.h): save 0x5f0470 / 0x5f04e0, load 0x5ee3e0 / 0x5ee450
struct CVehicleSaveStructure_File32 {
    CMatrix_File32 m_matrix;         // +0x0
    uint8_t pad_48;                  // +0x48
    uint8_t m_nPrimaryColor;         // +0x49
    uint8_t m_nSecondaryColor;       // +0x4a
    uint8_t m_nTertiaryColor;        // +0x4b
    uint8_t m_nQuaternaryColor;      // +0x4c
    uint8_t pad_4d;                  // +0x4d
    int16_t m_nAlarmState;           // +0x4e
    uint8_t m_nMaxPassengers;        // +0x50
    uint8_t pad_51[3];               // +0x51
    float field_54;                  // +0x54
    float field_58;                  // +0x58
    float field_5c;                  // +0x5c
    int32_t m_nVehicleUpperFlags;    // +0x60
    int32_t m_nVehicleLowerFlags;    // +0x64
};
FILE32_SIZE_CHECK(CVehicleSaveStructure_File32, 0x68);

// CWeapon (Weapon.h), as embedded in CPedSaveStructure
struct CWeapon_File32 {
    int32_t type;      // +0x0
    int32_t state;     // +0x4
    int32_t inClip;    // +0x8
    int32_t total;     // +0xc
    int32_t field_10;  // +0x10
    int16_t field_14;  // +0x14 (a union in CWeapon: also the bytes field_14b / field_15)
    int16_t pad_16;    // +0x16
    uint32_t m_pFxSystem_slot; // +0x18 CFxSystem*: written as it is and never read back: the ped's Extract (0x5f0190)
                               // reads type, total and inClip only
};
FILE32_SIZE_CHECK(CWeapon_File32, 0x1c);

// CPedSaveStructure (PedSaveStructure.h): save 0x5f1450, load 0x5f0350
struct CPedSaveStructure_File32 {
    float m_pos[3];                 // +0x0
    float m_Health;                 // +0xc
    float m_Armour;                 // +0x10
    CWeapon_File32 m_weapons[13];   // +0x14
    int8_t m_CreatedBy;             // +0x180
    int8_t m_ActiveWeaponSlot;      // +0x181
    uint8_t m_AreaCode;             // +0x182
    uint8_t pad_183;                // +0x183
    int32_t m_EnexIndex;            // +0x184
    int8_t m_FightingStyle;         // +0x188
    int8_t m_AllowedAttackMoves;    // +0x189
    uint8_t pad_18a[2];             // +0x18a
};
FILE32_SIZE_CHECK(CPedSaveStructure_File32, 0x18c);

// CPickup (Pickup.h): save 0x5ef1a0, load 0x5ef200 (620 records)
struct CPickup_File32 {
    float m_fRevenueValue;          // +0x0
    uint32_t m_pObject_slot;        // +0x4 CObject*: the loader sets it to 0 (and clears flag 8) when it is set
    int32_t m_nAmmo;                // +0x8
    int32_t m_nRegenerationTime;    // +0xc
    int16_t m_vecPos[3];            // +0x10 CompressedLargeVector
    int16_t m_nMoneyPerDay;         // +0x16
    int16_t m_nModelIndex;          // +0x18
    uint16_t m_nReferenceIndex;     // +0x1a
    uint8_t m_nPickupType;          // +0x1c
    uint8_t m_nFlags;               // +0x1d
    int16_t pad_1e;                 // +0x1e
};
FILE32_SIZE_CHECK(CPickup_File32, 0x20);

// tRadarTrace (RadarTrace.h): save 0x5f1580, load 0x5f10f0 (175 records)
struct tRadarTrace_File32 {
    int32_t m_nColour;              // +0x0
    int32_t m_nEntityHandle;        // +0x4
    CVector_File32 m_vPosition;     // +0x8
    uint16_t m_nCounter;            // +0x14
    int16_t pad_16;                 // +0x16
    float m_fSphereRadius;          // +0x18
    int16_t m_nBlipSize;            // +0x1c
    int16_t pad_1e;                 // +0x1e
    uint32_t m_entryExit_slot;      // +0x20 CEntryExit*: the saver stores the pool index + 1 (0 = none) and the
                                    // loader turns it back into the pool object: an index, not an address
    int8_t m_nBlipSprite;           // +0x24
    int8_t m_flags;                 // +0x25
    int8_t m_type;                  // +0x26
    int8_t pad_27;                  // +0x27
};
FILE32_SIZE_CHECK(tRadarTrace_File32, 0x28);

// CRunningScript (RunningScript.h): save 0x5f0980, load 0x5f0d00 (only scripts that are not streamed)
struct CRunningScript_File32 {
    uint32_t next_slot;             // +0x0 CRunningScript*: the loader keeps the list links it had before the read
    uint32_t prev_slot;             // +0x4 likewise
    char name[8];                   // +0x8
    uint32_t base_slot;             // +0x10 char*: read back as it is. 0 for the scripts that are saved (Init 0x469860;
                                    // only mission and streamed scripts set it, and neither is saved)
    uint32_t ip_slot;               // +0x14 char*: the loader replaces it with gScriptSpace + the offset saved after the record
    uint32_t stack_slot[8];         // +0x18 char*: likewise, 8 offsets after the ip (0 = empty)
    uint16_t sp;                    // +0x38
    int16_t pad_3a;                 // +0x3a
    int32_t locals[32];             // +0x3c
    int32_t timers[2];              // +0xbc
    int8_t active;                  // +0xc4
    int8_t condResult;              // +0xc5
    int8_t missionCleanup;          // +0xc6
    int8_t external;                // +0xc7
    int8_t field_c8;                // +0xc8
    uint8_t brainType;              // +0xc9
    int16_t pad_ca;                 // +0xca
    uint32_t wakeTime;              // +0xcc
    uint16_t andOrState;            // +0xd0
    int8_t notFlag;                 // +0xd2
    int8_t deathArrestCheck;        // +0xd3
    int8_t wastedOrBusted;          // +0xd4
    uint8_t pad_d5[3];              // +0xd5
    int32_t skipTarget;             // +0xd8
    int8_t isMission;               // +0xdc
    uint8_t pad_dd[3];              // +0xdd
};
FILE32_SIZE_CHECK(CRunningScript_File32, 0xe0);

// CBreakGeometry header (BreakGeometry.h): RW plugin stream write 0x5b38e0, read 0x5b39c0. The stream holds a
// 4-byte "present" flag (the low 4 bytes of the plugin's CBreakGeometry* slot), then this header, then the arrays
// in field order. The reader points each array slot at its part of one new block.
struct CBreakGeometry_File32 {
    int32_t field_0;                // +0x0
    uint16_t m_nNumVertices;        // +0x4
    int16_t field_6;                // +0x6
    uint32_t m_pVertexPos_slot;     // +0x8 float*: replaced by the reader
    uint32_t m_pTexCoors_slot;      // +0xc likewise
    uint32_t m_pVertColors_slot;    // +0x10 likewise
    uint16_t m_nNumFaces;           // +0x14
    int16_t field_16;               // +0x16
    uint32_t m_pFaces_slot;         // +0x18 likewise
    uint32_t m_pFaceMaterials_slot; // +0x1c likewise
    uint16_t m_nNumMaterials;       // +0x20
    int16_t field_22;               // +0x22
    uint32_t m_pTextures_slot;      // +0x24 likewise
    uint32_t m_pTextureNames_slot;  // +0x28 likewise
    uint32_t m_pMaskNames_slot;     // +0x2c likewise
    uint32_t m_pMaterialColors_slot; // +0x30 likewise
};
FILE32_SIZE_CHECK(CBreakGeometry_File32, 0x34);

// CPathNode (PathNode.h): the nodes*.dat records (gta3.img), read as one block by the path loader 0x456780
struct CPathNode_File32 {
    uint32_t m_pNext_slot;          // +0x0 CPathNode*: the files hold stale values from Rockstar's tools (0 in 1636
                                    // of 68237 nodes, addresses such as 0x1d73ba8 in the rest). Never read before set:
                                    // the path search (0x455230) sets both slots when it puts a node in a bucket
    uint32_t m_ppPrevNext_slot;     // +0x4 CPathNode**: likewise (0 in every node of the files)
    int16_t field_8;                // +0x8 x, 1/8 units
    int16_t field_a;                // +0xa y
    int16_t field_c;                // +0xc z
    int16_t m_totalDistFromOrigin;  // +0xe
    int16_t field_10;               // +0x10
    int16_t field_12;               // +0x12
    int16_t field_14;               // +0x14
    uint8_t field_16;               // +0x16
    int8_t field_17;                // +0x17
    uint8_t flags_18;               // +0x18 bit fields (PathNode.h: m_nNumLinks 0-3, f18_4 .. f18_7)
    uint8_t flags_19;               // +0x19 (f19_0 .. f19_45, 2 unnamed bits)
    uint8_t flags_1a;               // +0x1a (f1a_lo, f1a_hi)
    int8_t pad_1b;                  // +0x1b
};
FILE32_SIZE_CHECK(CPathNode_File32, 0x1c);

// EnvMapPipeMaterialDataBuffer (CustomCarEnvMapPipeline.h): the env map material plugin's stream data, read by
// ReadEnvMat (0x5f51f0) and packed into CustomEnvMapPipeMaterialData
struct EnvMapPipeMaterialDataBuffer_File32 {
    float scaleX;                   // +0x0
    float scaleY;                   // +0x4
    float transScaleX;              // +0x8
    float transScaleY;              // +0xc
    float shininess;                // +0x10
    uint32_t texture_slot;          // +0x14 RwTexture*: the packer (0x5f47a0) copies it into the material data's
                                    // Texture, which the renderer (0x5f2200) uses; SetupEnvMaterial replaces it only
                                    // for matfx env maps. Safe because the files hold 0: all 15642 chunks in gta3.img
};
FILE32_SIZE_CHECK(EnvMapPipeMaterialDataBuffer_File32, 0x18);
