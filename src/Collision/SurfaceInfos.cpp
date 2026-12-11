// CSurfaceInfos: surface flags and the adhesion, surface and audio table loaders.
#include "SurfaceInfos.h"
#include "ColPoint.h"
#include "FileIO.h"
#include <stdio.h>
#include <string.h>

char* LoadLine(FILE* f); // 0x547000
extern float gWetRoads; // 0xd0d058 road wetness

// 0x573f40
void CSurfaceInfos::LoadAdhesionTable() {
    char name[0x100];
    SetWorkDir("");
    FILE* f = FileOpen("data\\surface.dat", "rb");
    int row = 0;

    for (char* line = LoadLine(f); line; line = LoadLine(f)) {
        if (line[0] == ';' || line[0] == 0)
            continue;
        sscanf(line, "%s", name);
        while (*line != ' ' && *line != '\t')
            line++;

        for (int col = 0; col <= row; col++) {
            while (*line == ' ' || *line == '\t')
                line++;

            float v = 0.0f;
            if (*line != '-')
                sscanf(line, "%f", &v);

            while (*line != ' ' && *line != '\t' && *line != 0)
                line++;

            adhesion[row][col] = v;
            adhesion[col][row] = v;
        }
        row++;
    }

    FileClose(f);
}

// 0x574070
int CSurfaceInfos::GetSurfaceIdFromName(const char* name) {
    if (!strcmp(name, "DEFAULT")) return 0;
    if (!strcmp(name, "TARMAC")) return 1;
    if (!strcmp(name, "TARMAC_FUCKED")) return 2;
    if (!strcmp(name, "TARMAC_REALLYFUCKED")) return 3;
    if (!strcmp(name, "PAVEMENT")) return 4;
    if (!strcmp(name, "PAVEMENT_FUCKED")) return 5;
    if (!strcmp(name, "GRAVEL")) return 6;
    if (!strcmp(name, "FUCKED_CONCRETE")) return 7;
    if (!strcmp(name, "PAINTED_GROUND")) return 8;
    if (!strcmp(name, "GRASS_SHORT_LUSH")) return 9;
    if (!strcmp(name, "GRASS_MEDIUM_LUSH")) return 10;
    if (!strcmp(name, "GRASS_LONG_LUSH")) return 11;
    if (!strcmp(name, "GRASS_SHORT_DRY")) return 12;
    if (!strcmp(name, "GRASS_MEDIUM_DRY")) return 13;
    if (!strcmp(name, "GRASS_LONG_DRY")) return 14;
    if (!strcmp(name, "GOLFGRASS_ROUGH")) return 15;
    if (!strcmp(name, "GOLFGRASS_SMOOTH")) return 16;
    if (!strcmp(name, "STEEP_SLIDYGRASS")) return 17;
    if (!strcmp(name, "STEEP_CLIFF")) return 18;
    if (!strcmp(name, "FLOWERBED")) return 19;
    if (!strcmp(name, "MEADOW")) return 20;
    if (!strcmp(name, "WASTEGROUND")) return 21;
    if (!strcmp(name, "WOODLANDGROUND")) return 22;
    if (!strcmp(name, "VEGETATION")) return 23;
    if (!strcmp(name, "MUD_WET")) return 24;
    if (!strcmp(name, "MUD_DRY")) return 25;
    if (!strcmp(name, "DIRT")) return 26;
    if (!strcmp(name, "DIRTTRACK")) return 27;
    if (!strcmp(name, "SAND_DEEP")) return 28;
    if (!strcmp(name, "SAND_MEDIUM")) return 29;
    if (!strcmp(name, "SAND_COMPACT")) return 30;
    if (!strcmp(name, "SAND_ARID")) return 31;
    if (!strcmp(name, "SAND_MORE")) return 32;
    if (!strcmp(name, "SAND_BEACH")) return 33;
    if (!strcmp(name, "CONCRETE_BEACH")) return 34;
    if (!strcmp(name, "ROCK_DRY")) return 35;
    if (!strcmp(name, "ROCK_WET")) return 36;
    if (!strcmp(name, "ROCK_CLIFF")) return 37;
    if (!strcmp(name, "WATER_RIVERBED")) return 38;
    if (!strcmp(name, "WATER_SHALLOW")) return 39;
    if (!strcmp(name, "CORNFIELD")) return 40;
    if (!strcmp(name, "HEDGE")) return 41;
    if (!strcmp(name, "WOOD_CRATES")) return 42;
    if (!strcmp(name, "WOOD_SOLID")) return 43;
    if (!strcmp(name, "WOOD_THIN")) return 44;
    if (!strcmp(name, "GLASS")) return 45;
    if (!strcmp(name, "GLASS_WINDOWS_LARGE")) return 46;
    if (!strcmp(name, "GLASS_WINDOWS_SMALL")) return 47;
    if (!strcmp(name, "EMPTY1")) return 48;
    if (!strcmp(name, "EMPTY2")) return 49;
    if (!strcmp(name, "GARAGE_DOOR")) return 50;
    if (!strcmp(name, "THICK_METAL_PLATE")) return 51;
    if (!strcmp(name, "SCAFFOLD_POLE")) return 52;
    if (!strcmp(name, "LAMP_POST")) return 53;
    if (!strcmp(name, "METAL_GATE")) return 54;
    if (!strcmp(name, "METAL_CHAIN_FENCE")) return 55;
    if (!strcmp(name, "GIRDER")) return 56;
    if (!strcmp(name, "FIRE_HYDRANT")) return 57;
    if (!strcmp(name, "CONTAINER")) return 58;
    if (!strcmp(name, "NEWS_VENDOR")) return 59;
    if (!strcmp(name, "WHEELBASE")) return 60;
    if (!strcmp(name, "CARDBOARDBOX")) return 61;
    if (!strcmp(name, "PED")) return 62;
    if (!strcmp(name, "CAR")) return 63;
    if (!strcmp(name, "CAR_PANEL")) return 64;
    if (!strcmp(name, "CAR_MOVINGCOMPONENT")) return 65;
    if (!strcmp(name, "TRANSPARENT_CLOTH")) return 66;
    if (!strcmp(name, "RUBBER")) return 67;
    if (!strcmp(name, "PLASTIC")) return 68;
    if (!strcmp(name, "TRANSPARENT_STONE")) return 69;
    if (!strcmp(name, "WOOD_BENCH")) return 70;
    if (!strcmp(name, "CARPET")) return 71;
    if (!strcmp(name, "FLOORBOARD")) return 72;
    if (!strcmp(name, "STAIRSWOOD")) return 73;
    if (!strcmp(name, "P_SAND")) return 74;
    if (!strcmp(name, "P_SAND_DENSE")) return 75;
    if (!strcmp(name, "P_SAND_ARID")) return 76;
    if (!strcmp(name, "P_SAND_COMPACT")) return 77;
    if (!strcmp(name, "P_SAND_ROCKY")) return 78;
    if (!strcmp(name, "P_SANDBEACH")) return 79;
    if (!strcmp(name, "P_GRASS_SHORT")) return 80;
    if (!strcmp(name, "P_GRASS_MEADOW")) return 81;
    if (!strcmp(name, "P_GRASS_DRY")) return 82;
    if (!strcmp(name, "P_WOODLAND")) return 83;
    if (!strcmp(name, "P_WOODDENSE")) return 84;
    if (!strcmp(name, "P_ROADSIDE")) return 85;
    if (!strcmp(name, "P_ROADSIDEDES")) return 86;
    if (!strcmp(name, "P_FLOWERBED")) return 87;
    if (!strcmp(name, "P_WASTEGROUND")) return 88;
    if (!strcmp(name, "P_CONCRETE")) return 89;
    if (!strcmp(name, "P_OFFICEDESK")) return 90;
    if (!strcmp(name, "P_711SHELF1")) return 91;
    if (!strcmp(name, "P_711SHELF2")) return 92;
    if (!strcmp(name, "P_711SHELF3")) return 93;
    if (!strcmp(name, "P_RESTUARANTTABLE")) return 94;
    if (!strcmp(name, "P_BARTABLE")) return 95;
    if (!strcmp(name, "P_UNDERWATERLUSH")) return 96;
    if (!strcmp(name, "P_UNDERWATERBARREN")) return 97;
    if (!strcmp(name, "P_UNDERWATERCORAL")) return 98;
    if (!strcmp(name, "P_UNDERWATERDEEP")) return 99;
    if (!strcmp(name, "P_RIVERBED")) return 100;
    if (!strcmp(name, "P_RUBBLE")) return 101;
    if (!strcmp(name, "P_BEDROOMFLOOR")) return 102;
    if (!strcmp(name, "P_KIRCHENFLOOR")) return 103;
    if (!strcmp(name, "P_LIVINGRMFLOOR")) return 104;
    if (!strcmp(name, "P_CORRIDORFLOOR")) return 105;
    if (!strcmp(name, "P_711FLOOR")) return 106;
    if (!strcmp(name, "P_FASTFOODFLOOR")) return 107;
    if (!strcmp(name, "P_SKANKYFLOOR")) return 108;
    if (!strcmp(name, "P_MOUNTAIN")) return 109;
    if (!strcmp(name, "P_MARSH")) return 110;
    if (!strcmp(name, "P_BUSHY")) return 111;
    if (!strcmp(name, "P_BUSHYMIX")) return 112;
    if (!strcmp(name, "P_BUSHYDRY")) return 113;
    if (!strcmp(name, "P_BUSHYMID")) return 114;
    if (!strcmp(name, "P_GRASSWEEFLOWERS")) return 115;
    if (!strcmp(name, "P_GRASSDRYTALL")) return 116;
    if (!strcmp(name, "P_GRASSLUSHTALL")) return 117;
    if (!strcmp(name, "P_GRASSGRNMIX")) return 118;
    if (!strcmp(name, "P_GRASSBRNMIX")) return 119;
    if (!strcmp(name, "P_GRASSLOW")) return 120;
    if (!strcmp(name, "P_GRASSROCKY")) return 121;
    if (!strcmp(name, "P_GRASSSMALLTREES")) return 122;
    if (!strcmp(name, "P_DIRTROCKY")) return 123;
    if (!strcmp(name, "P_DIRTWEEDS")) return 124;
    if (!strcmp(name, "P_GRASSWEEDS")) return 125;
    if (!strcmp(name, "P_RIVEREDGE")) return 126;
    if (!strcmp(name, "P_POOLSIDE")) return 127;
    if (!strcmp(name, "P_FORESTSTUMPS")) return 128;
    if (!strcmp(name, "P_FORESTSTICKS")) return 129;
    if (!strcmp(name, "P_FORRESTLEAVES")) return 130;
    if (!strcmp(name, "P_DESERTROCKS")) return 131;
    if (!strcmp(name, "P_FORRESTDRY")) return 132;
    if (!strcmp(name, "P_SPARSEFLOWERS")) return 133;
    if (!strcmp(name, "P_BUILDINGSITE")) return 134;
    if (!strcmp(name, "P_DOCKLANDS")) return 135;
    if (!strcmp(name, "P_INDUSTRIAL")) return 136;
    if (!strcmp(name, "P_INDUSTJETTY")) return 137;
    if (!strcmp(name, "P_CONCRETELITTER")) return 138;
    if (!strcmp(name, "P_ALLEYRUBISH")) return 139;
    if (!strcmp(name, "P_JUNKYARDPILES")) return 140;
    if (!strcmp(name, "P_JUNKYARDGRND")) return 141;
    if (!strcmp(name, "P_DUMP")) return 142;
    if (!strcmp(name, "P_CACTUSDENSE")) return 143;
    if (!strcmp(name, "P_AIRPORTGRND")) return 144;
    if (!strcmp(name, "P_CORNFIELD")) return 145;
    if (!strcmp(name, "P_GRASSLIGHT")) return 146;
    if (!strcmp(name, "P_GRASSLIGHTER")) return 147;
    if (!strcmp(name, "P_GRASSLIGHTER2")) return 148;
    if (!strcmp(name, "P_GRASSMID1")) return 149;
    if (!strcmp(name, "P_GRASSMID2")) return 150;
    if (!strcmp(name, "P_GRASSDARK")) return 151;
    if (!strcmp(name, "P_GRASSDARK2")) return 152;
    if (!strcmp(name, "P_GRASSDIRTMIX")) return 153;
    if (!strcmp(name, "P_RIVERBEDSTONE")) return 154;
    if (!strcmp(name, "P_RIVERBEDSHALLOW")) return 155;
    if (!strcmp(name, "P_RIVERBEDWEEDS")) return 156;
    if (!strcmp(name, "P_SEAWEED")) return 157;
    if (!strcmp(name, "DOOR")) return 158;
    if (!strcmp(name, "PLASTICBARRIER")) return 159;
    if (!strcmp(name, "PARKGRASS")) return 160;
    if (!strcmp(name, "STAIRSSTONE")) return 161;
    if (!strcmp(name, "STAIRSMETAL")) return 162;
    if (!strcmp(name, "STAIRSCARPET")) return 163;
    if (!strcmp(name, "FLOORMETAL")) return 164;
    if (!strcmp(name, "FLOORCONCRETE")) return 165;
    if (!strcmp(name, "BIN_BAG")) return 166;
    if (!strcmp(name, "THIN_METAL_SHEET")) return 167;
    if (!strcmp(name, "METAL_BARREL")) return 168;
    if (!strcmp(name, "PLASTIC_CONE")) return 169;
    if (!strcmp(name, "PLASTIC_DUMPSTER")) return 170;
    if (!strcmp(name, "METAL_DUMPSTER")) return 171;
    if (!strcmp(name, "WOOD_PICKET_FENCE")) return 172;
    if (!strcmp(name, "WOOD_SLATTED_FENCE")) return 173;
    if (!strcmp(name, "WOOD_RANCH_FENCE")) return 174;
    if (!strcmp(name, "UNBREAKABLE_GLASS")) return 175;
    if (!strcmp(name, "HAY_BALE")) return 176;
    if (!strcmp(name, "GORE")) return 177;
    if (!strcmp(name, "RAILTRACK")) return 178;
    return 0;
}

// 0x576d40
CSurfaceEntry::AdhesionGroup CSurfaceInfos::GetAdhesionGroup(int surface) { return entries[surface].adhesionGroup; }

// 0x576d60
float CSurfaceInfos::GetTyreGrip(int surface) {
    return entries[surface].grip / 10.0;
}

// 0x576d90
float CSurfaceInfos::GetWetMultiplier(int surface) {
    float wetGrip = entries[surface].wetGrip / 100.0;
    return wetGrip * gWetRoads + 1.0;
}

// 0x576dd0
CSurfaceEntry::SkidmarkType CSurfaceInfos::GetSkidmarkType(int surface) { return entries[surface].skidmarkType; }

// 0x576df0
CSurfaceEntry::FrictionEffect CSurfaceInfos::GetFrictionEffect(int surface) { return entries[surface].frictionEffect; }

// 0x576e10
CSurfaceEntry::BulletFx CSurfaceInfos::GetBulletFx(int surface) { return entries[surface].bulletFx; }

// 0x576e30
bool CSurfaceInfos::IsSoftLanding(int surface) { return entries[surface].isSoftLanding; }

// 0x576e50
bool CSurfaceInfos::IsSeeThrough(int surface) { return entries[surface].isSeeThrough; }

// 0x576e70
bool CSurfaceInfos::IsShootThrough(int surface) { return entries[surface].isShootThrough; }

// 0x576e90
bool CSurfaceInfos::IsSand(int surface) { return entries[surface].isSand; }

// 0x576eb0
bool CSurfaceInfos::IsWater(int surface) { return entries[surface].isWater; }

// 0x576ed0
bool CSurfaceInfos::IsShallowWater(int surface) { return entries[surface].isShallowWater; }

// 0x576ef0
bool CSurfaceInfos::IsBeach(int surface) { return entries[surface].isBeach; }

// 0x576f10
bool CSurfaceInfos::IsSteepSlope(int surface) { return entries[surface].isSteepSlope; }

// 0x576f30
bool CSurfaceInfos::IsGlass(int surface) { return entries[surface].isGlass; }

// 0x576f50
bool CSurfaceInfos::IsStairs(int surface) { return entries[surface].isStairs; }

// 0x576f70
bool CSurfaceInfos::IsSkateable(int surface) { return entries[surface].isSkateable; }

// 0x576f90
bool CSurfaceInfos::IsPavement(int surface) { return entries[surface].isPavement; }

// 0x576fb0
int CSurfaceInfos::GetRoughness(int surface) { return entries[surface].roughness; }

// 0x576fd0
int CSurfaceInfos::GetFlammability(int surface) { return entries[surface].flammability; }

// 0x576ff0
bool CSurfaceInfos::CreatesSparks(int surface) { return entries[surface].createsSparks; }

// 0x577010
bool CSurfaceInfos::CantSprintOn(int surface) { return entries[surface].cantSprintOn; }

// 0x577030
bool CSurfaceInfos::LeavesFootsteps(int surface) { return entries[surface].leavesFootsteps; }

// 0x577050
bool CSurfaceInfos::ProducesFootDust(int surface) { return entries[surface].producesFootDust; }

// 0x577070
bool CSurfaceInfos::MakesCarDirty(int surface) { return entries[surface].makesCarDirty != 0; }

// 0x577090
bool CSurfaceInfos::MakesCarClean(int surface) { return entries[surface].makesCarClean; }

// 0x5770b0
bool CSurfaceInfos::CreatesWheelGrass(int surface) { return entries[surface].createsWheelGrass; }

// 0x5770d0
bool CSurfaceInfos::CreatesWheelGravel(int surface) { return entries[surface].createsWheelGravel; }

// 0x5770f0
bool CSurfaceInfos::CreatesWheelMud(int surface) { return entries[surface].createsWheelMud; }

// 0x577110
bool CSurfaceInfos::CreatesWheelDust(int surface) { return entries[surface].createsWheelDust; }

// 0x577130
bool CSurfaceInfos::CreatesWheelSand(int surface) { return entries[surface].createsWheelSand; }

// 0x577150
bool CSurfaceInfos::CreatesWheelSpray(int surface) { return entries[surface].createsWheelSpray; }

// 0x577170
bool CSurfaceInfos::CreatesPlants(int surface) { return entries[surface].createsPlants; }

// 0x577190
bool CSurfaceInfos::CreatesObjects(int surface) { return entries[surface].createsObjects; }

// 0x5771b0
bool CSurfaceInfos::CanClimb(int surface) { return entries[surface].canClimb; }

// 0x5771d0
bool CSurfaceInfos::IsAudioConcrete(int surface) { return entries[surface].isAudioConcrete; }

// 0x5771f0
bool CSurfaceInfos::IsAudioGrass(int surface) { return entries[surface].isAudioGrass; }

// 0x577210
bool CSurfaceInfos::IsAudioSand(int surface) { return entries[surface].isAudioSand; }

// 0x577230
bool CSurfaceInfos::IsAudioGravel(int surface) { return entries[surface].isAudioGravel; }

// 0x577250
bool CSurfaceInfos::IsAudioWood(int surface) { return entries[surface].isAudioWood; }

// 0x577270
bool CSurfaceInfos::IsAudioWater(int surface) { return entries[surface].isAudioWater; }

// 0x577290
bool CSurfaceInfos::IsAudioMetal(int surface) { return entries[surface].isAudioMetal; }

// 0x5772b0
bool CSurfaceInfos::IsAudioLongGrass(int surface) { return entries[surface].isAudioLongGrass; }

// 0x5772d0
bool CSurfaceInfos::IsAudioTile(int surface) { return entries[surface].isAudioTile; }

// 0x5772f0
float CSurfaceInfos::GetAdhesiveLimit(CColPoint* colPoint) {
    return adhesion[entries[colPoint->surfaceB].adhesionGroup][entries[colPoint->surfaceA].adhesionGroup];
}

// 0x577330
void CSurfaceInfos::LoadSurfaceInfos() {
    char surfaceName[0x40], adhesionGroupName[0x20], skidmarkName[0x20], frictionEffectName[0x20], bulletFxName[0x20];
    float tyreGrip, wetGrip;
    int softLanding, seeThrough, shootThrough, sand, water, shallowWater, beach, steepSlope,
        glass, stairs, skateable, pavement, roughness, flammability, createsSparks,
        cantSprintOn, leavesFootsteps, producesFootDust, makesCarDirty;
    int makesCarClean, wheelGrass, wheelGravel, wheelMud, wheelDust, wheelSand,
        wheelSpray, createsPlants, createsObjects, canClimb;
    FILE* file = FileOpen("data\\surfinfo.dat", "r");
    for (char* line = LoadLine(file); line; line = LoadLine(file)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %s %f %f %s %s %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %s",
               surfaceName, adhesionGroupName, &tyreGrip, &wetGrip, skidmarkName, frictionEffectName, &softLanding, &seeThrough, &shootThrough, &sand, &water, &shallowWater, &beach, &steepSlope, &glass,
               &stairs, &skateable, &pavement, &roughness, &flammability, &createsSparks, &cantSprintOn, &leavesFootsteps, &producesFootDust, &makesCarDirty, &makesCarClean, &wheelGrass,
               &wheelGravel, &wheelMud, &wheelDust, &wheelSand, &wheelSpray, &createsPlants, &createsObjects, &canClimb, bulletFxName);
        int id = GetSurfaceIdFromName(surfaceName);
        if (!strcmp(adhesionGroupName, "RUBBER"))
            entries[id].adhesionGroup = CSurfaceEntry::ADHESION_RUBBER;
        else if (!strcmp(adhesionGroupName, "HARD"))
            entries[id].adhesionGroup = CSurfaceEntry::ADHESION_HARD;
        else if (!strcmp(adhesionGroupName, "ROAD"))
            entries[id].adhesionGroup = CSurfaceEntry::ADHESION_ROAD;
        else if (!strcmp(adhesionGroupName, "LOOSE"))
            entries[id].adhesionGroup = CSurfaceEntry::ADHESION_LOOSE;
        else if (!strcmp(adhesionGroupName, "SAND"))
            entries[id].adhesionGroup = CSurfaceEntry::ADHESION_SAND;
        else if (!strcmp(adhesionGroupName, "WET"))
            entries[id].adhesionGroup = CSurfaceEntry::ADHESION_WET;
        entries[id].grip = tyreGrip * 10.0;
        entries[id].wetGrip = wetGrip * 100.0;
        if (!strcmp(skidmarkName, "DEFAULT"))
            entries[id].skidmarkType = CSurfaceEntry::SKIDMARK_DEFAULT;
        else if (!strcmp(skidmarkName, "SANDY"))
            entries[id].skidmarkType = CSurfaceEntry::SKIDMARK_SANDY;
        else if (!strcmp(skidmarkName, "MUDDY"))
            entries[id].skidmarkType = CSurfaceEntry::SKIDMARK_MUDDY;
        if (!strcmp(frictionEffectName, "NONE"))
            entries[id].frictionEffect = CSurfaceEntry::FRICTION_NONE;
        else if (!strcmp(frictionEffectName, "SPARKS"))
            entries[id].frictionEffect = CSurfaceEntry::FRICTION_SPARKS;
        if (!strcmp(bulletFxName, "NONE"))
            entries[id].bulletFx = CSurfaceEntry::BULLET_NONE;
        else if (!strcmp(bulletFxName, "SPARKS"))
            entries[id].bulletFx = CSurfaceEntry::BULLET_SPARKS;
        else if (!strcmp(bulletFxName, "SAND"))
            entries[id].bulletFx = CSurfaceEntry::BULLET_SAND;
        else if (!strcmp(bulletFxName, "WOOD"))
            entries[id].bulletFx = CSurfaceEntry::BULLET_WOOD;
        else if (!strcmp(bulletFxName, "DUST"))
            entries[id].bulletFx = CSurfaceEntry::BULLET_DUST;
        // Matching: pack the parsed low bits in retail order; individual field stores differ.
        unsigned primaryAttributes = makesCarDirty & 1;
        primaryAttributes = (primaryAttributes << 1) | (producesFootDust & 1);
        primaryAttributes = (primaryAttributes << 1) | (leavesFootsteps & 1);
        primaryAttributes = (primaryAttributes << 1) | (cantSprintOn & 1);
        primaryAttributes = (primaryAttributes << 1) | (createsSparks & 1);
        primaryAttributes = (primaryAttributes << 2) | (flammability & 3);
        primaryAttributes = (primaryAttributes << 2) | (roughness & 3);
        primaryAttributes = (primaryAttributes << 1) | (pavement & 1);
        primaryAttributes = (primaryAttributes << 1) | (skateable & 1);
        primaryAttributes = (primaryAttributes << 1) | (stairs & 1);
        primaryAttributes = (primaryAttributes << 1) | (glass & 1);
        primaryAttributes = (primaryAttributes << 1) | (steepSlope & 1);
        primaryAttributes = (primaryAttributes << 1) | (beach & 1);
        primaryAttributes = (primaryAttributes << 1) | (shallowWater & 1);
        primaryAttributes = (primaryAttributes << 1) | (water & 1);
        primaryAttributes = (primaryAttributes << 1) | (sand & 1);
        primaryAttributes = (primaryAttributes << 1) | (shootThrough & 1);
        primaryAttributes = (primaryAttributes << 1) | (seeThrough & 1);
        primaryAttributes = (primaryAttributes << 1) | (softLanding & 1);
        entries[id].flags = (entries[id].flags & CSurfaceEntry::PRIMARY_CATEGORIES_MASK) | (primaryAttributes << CSurfaceEntry::PRIMARY_ATTRIBUTES_SHIFT);
        unsigned secondaryAttributes = canClimb & 1;
        secondaryAttributes = (secondaryAttributes << 1) | (createsObjects & 1);
        secondaryAttributes = (secondaryAttributes << 1) | (createsPlants & 1);
        secondaryAttributes = (secondaryAttributes << 1) | (wheelSpray & 1);
        secondaryAttributes = (secondaryAttributes << 1) | (wheelSand & 1);
        secondaryAttributes = (secondaryAttributes << 1) | (wheelDust & 1);
        secondaryAttributes = (secondaryAttributes << 1) | (wheelMud & 1);
        secondaryAttributes = (secondaryAttributes << 1) | (wheelGravel & 1);
        secondaryAttributes = (secondaryAttributes << 1) | (wheelGrass & 1);
        secondaryAttributes = (secondaryAttributes << 1) | (makesCarClean & 1);
        entries[id].flags2 = (entries[id].flags2 & ~CSurfaceEntry::SECONDARY_ATTRIBUTES_MASK) | secondaryAttributes;
    }
    FileClose(file);
}

// 0x577a90
void CSurfaceInfos::LoadSurfaceAudioInfos() {
    char surfaceName[0x40];
    int concrete, grass, sand, gravel, wood, water, metal, longGrass, tile;
    FILE* file = FileOpen("data\\surfaud.dat", "r");
    for (char* line = LoadLine(file); line; line = LoadLine(file)) {
        if (line[0] == '#' || line[0] == 0)
            continue;
        sscanf(line, "%s %d %d %d %d %d %d %d %d %d", surfaceName, &concrete, &grass, &sand, &gravel, &wood, &water, &metal, &longGrass, &tile);
        unsigned* audioFlags = &entries[GetSurfaceIdFromName(surfaceName)].flags2;
        // Matching: keep this packed write and the reverse column order.
        unsigned bits = tile & 1;
        bits = (bits << 1) | (longGrass & 1);
        bits = (bits << 1) | (metal & 1);
        bits = (bits << 1) | (water & 1);
        bits = (bits << 1) | (wood & 1);
        bits = (bits << 1) | (gravel & 1);
        bits = (bits << 1) | (sand & 1);
        bits = (bits << 1) | (grass & 1);
        bits = (bits << 1) | (concrete & 1);
        *audioFlags = (*audioFlags & ~CSurfaceEntry::AUDIO_FLAGS_MASK) | (bits << CSurfaceEntry::AUDIO_FLAGS_SHIFT);
    }
    FileClose(file);
}

// 0x577bb0
void CSurfaceInfos::Initialise() {
    LoadAdhesionTable();
    LoadSurfaceInfos();
    LoadSurfaceAudioInfos();
}

// Behavioural name only: retail loads the float argument and returns it unchanged.
// 0x577be0
float DeadCode1(float n) { return n; }

// Retail leaf entries return incoming ECX without accessing storage. The owning
// types are unestablished; fastcall adapters preserve the observed x86 ABI.
// 0x577bd0
void* __fastcall DeadCode2(void* p) { return p; }
