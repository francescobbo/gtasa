#pragma once

// One 12-byte entry of the surface table at 0xc0c750 + 0x90 (data\surfinfo.dat,
// data\surfaud.dat) (named by what it is: one entry of CSurfaceInfos::entries)
struct CSurfaceEntry {
    // These are unsigned bitfields: a signed 3-bit enum would read 4..7 as negative.
    enum AdhesionGroup : unsigned int { ADHESION_RUBBER, ADHESION_HARD, ADHESION_ROAD, ADHESION_LOOSE, ADHESION_SAND, ADHESION_WET };
    enum SkidmarkType : unsigned int { SKIDMARK_DEFAULT, SKIDMARK_MUDDY, SKIDMARK_SANDY };
    enum FrictionEffect : unsigned int { FRICTION_NONE, FRICTION_SPARKS };
    enum BulletFx : unsigned int { BULLET_NONE, BULLET_SPARKS, BULLET_SAND, BULLET_WOOD, BULLET_DUST };

    // Packed loader writes preserve the named bitfields outside each group.
    enum FlagPacking : unsigned int {
        PRIMARY_ATTRIBUTES_SHIFT = 11,
        PRIMARY_CATEGORIES_MASK = (1u << PRIMARY_ATTRIBUTES_SHIFT) - 1u,
        SECONDARY_ATTRIBUTES_MASK = (1u << 10) - 1u,
        AUDIO_FLAGS_SHIFT = 10,
        AUDIO_FLAGS_MASK = 0x1ffu << AUDIO_FLAGS_SHIFT
    };

    signed char grip;    // +0x0: tyre grip * 10; getter sign-extends the byte
    signed char wetGrip; // +0x1: wet grip * 100; includes negative adjustments
    union {
        struct {
            AdhesionGroup adhesionGroup : 3;              // +0x4, bits 0..2
            SkidmarkType skidmarkType : 2;               // +0x4, bits 3..4
            FrictionEffect frictionEffect : 3;             // +0x4, bits 5..7
            BulletFx bulletFx : 3;                   // +0x4, bits 8..10
            unsigned int isSoftLanding : 1;              // +0x4, bit 11
            unsigned int isSeeThrough : 1;               // +0x4, bit 12
            unsigned int isShootThrough : 1;             // +0x4, bit 13
            unsigned int isSand : 1;                     // +0x4, bit 14
            unsigned int isWater : 1;                    // +0x4, bit 15
            unsigned int isShallowWater : 1;             // +0x4, bit 16
            unsigned int isBeach : 1;                    // +0x4, bit 17
            unsigned int isSteepSlope : 1;               // +0x4, bit 18
            unsigned int isGlass : 1;                    // +0x4, bit 19
            unsigned int isStairs : 1;                   // +0x4, bit 20
            unsigned int isSkateable : 1;                // +0x4, bit 21
            unsigned int isPavement : 1;                 // +0x4, bit 22
            unsigned int roughness : 2;                  // +0x4, bits 23..24
            unsigned int flammability : 2;               // +0x4, bits 25..26
            unsigned int createsSparks : 1;              // +0x4, bit 27
            unsigned int cantSprintOn : 1;               // +0x4, bit 28
            unsigned int leavesFootsteps : 1;            // +0x4, bit 29
            unsigned int producesFootDust : 1;           // +0x4, bit 30
            unsigned int makesCarDirty : 1;              // +0x4, bit 31
            unsigned int makesCarClean : 1;              // +0x8, bit 0
            unsigned int createsWheelGrass : 1;          // +0x8, bit 1
            unsigned int createsWheelGravel : 1;         // +0x8, bit 2
            unsigned int createsWheelMud : 1;            // +0x8, bit 3
            unsigned int createsWheelDust : 1;           // +0x8, bit 4
            unsigned int createsWheelSand : 1;           // +0x8, bit 5
            unsigned int createsWheelSpray : 1;          // +0x8, bit 6
            unsigned int createsPlants : 1;              // +0x8, bit 7
            unsigned int createsObjects : 1;             // +0x8, bit 8
            unsigned int canClimb : 1;                   // +0x8, bit 9
            unsigned int isAudioConcrete : 1;            // +0x8, bit 10
            unsigned int isAudioGrass : 1;               // +0x8, bit 11
            unsigned int isAudioSand : 1;                // +0x8, bit 12
            unsigned int isAudioGravel : 1;              // +0x8, bit 13
            unsigned int isAudioWood : 1;                // +0x8, bit 14
            unsigned int isAudioWater : 1;               // +0x8, bit 15
            unsigned int isAudioMetal : 1;               // +0x8, bit 16
            unsigned int isAudioLongGrass : 1;           // +0x8, bit 17
            unsigned int isAudioTile : 1;                // +0x8, bit 18
            unsigned int  : 13;                          // +0x8, bits 19..31
        };
        struct {
            unsigned int flags;  // +0x4
            unsigned int flags2; // +0x8
        };
    };
};
class CColPoint;

// Names follow the documented columns of data/surfinfo.dat and data/surfaud.dat.
// LoadSurfaceInfos/LoadSurfaceAudioInfos pack those columns into the getter bits.
class CSurfaceInfos {
public:
    void LoadAdhesionTable();                        // 0x573f40
    int GetSurfaceIdFromName(const char* name);      // 0x574070
    CSurfaceEntry::AdhesionGroup GetAdhesionGroup(int surface); // 0x576d40
    float GetTyreGrip(int surface);                  // 0x576d60
    float GetWetMultiplier(int surface);             // 0x576d90
    CSurfaceEntry::SkidmarkType GetSkidmarkType(int surface); // 0x576dd0
    CSurfaceEntry::FrictionEffect GetFrictionEffect(int surface); // 0x576df0
    CSurfaceEntry::BulletFx GetBulletFx(int surface);   // 0x576e10
    bool IsSoftLanding(int surface);                 // 0x576e30
    bool IsSeeThrough(int surface);                  // 0x576e50
    bool IsShootThrough(int surface);                // 0x576e70
    bool IsSand(int surface);                        // 0x576e90
    bool IsWater(int surface);                       // 0x576eb0
    bool IsShallowWater(int surface);                // 0x576ed0
    bool IsBeach(int surface);                       // 0x576ef0
    bool IsSteepSlope(int surface);                  // 0x576f10
    bool IsGlass(int surface);                       // 0x576f30
    bool IsStairs(int surface);                      // 0x576f50
    bool IsSkateable(int surface);                   // 0x576f70
    bool IsPavement(int surface);                    // 0x576f90
    int GetRoughness(int surface);                   // 0x576fb0
    int GetFlammability(int surface);                // 0x576fd0
    bool CreatesSparks(int surface);                 // 0x576ff0
    bool CantSprintOn(int surface);                  // 0x577010
    bool LeavesFootsteps(int surface);               // 0x577030
    bool ProducesFootDust(int surface);              // 0x577050
    bool MakesCarDirty(int surface);                 // 0x577070
    bool MakesCarClean(int surface);                 // 0x577090
    bool CreatesWheelGrass(int surface);             // 0x5770b0
    bool CreatesWheelGravel(int surface);            // 0x5770d0
    bool CreatesWheelMud(int surface);               // 0x5770f0
    bool CreatesWheelDust(int surface);              // 0x577110
    bool CreatesWheelSand(int surface);              // 0x577130
    bool CreatesWheelSpray(int surface);             // 0x577150
    bool CreatesPlants(int surface);                 // 0x577170
    bool CreatesObjects(int surface);                // 0x577190
    bool CanClimb(int surface);                      // 0x5771b0
    bool IsAudioConcrete(int surface);               // 0x5771d0
    bool IsAudioGrass(int surface);                  // 0x5771f0
    bool IsAudioSand(int surface);                   // 0x577210
    bool IsAudioGravel(int surface);                 // 0x577230
    bool IsAudioWood(int surface);                   // 0x577250
    bool IsAudioWater(int surface);                  // 0x577270
    bool IsAudioMetal(int surface);                  // 0x577290
    bool IsAudioLongGrass(int surface);              // 0x5772b0
    bool IsAudioTile(int surface);                   // 0x5772d0
    float GetAdhesiveLimit(CColPoint* colPoint);      // 0x5772f0
    void LoadSurfaceInfos();                         // 0x577330
    void LoadSurfaceAudioInfos();                    // 0x577a90
    void Initialise();                               // 0x577bb0
    float adhesion[6][6];                       // +0x0 (from Stats.cpp)
    CSurfaceEntry entries[179];                 // +0x90 (from Stats.cpp)
};
extern CSurfaceInfos gSurfaceInfos; // 0xc0c750
