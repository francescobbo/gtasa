#pragma once
// CSurfaceInfos: shared class of the units' copies CSurfaceInfos_415, CSurfaceInfos_4162, CSurfaceInfos_4ec, CSurfaceInfos_504, CSurfaceInfos_55, CSurfaceInfos_556, CSurfaceInfos_55c, CSurfaceInfos_5ba, CSurfaceInfos_5f7, CSurfaceInfos_5f7c, CSurfaceInfos_5f9, CSurfaceInfos_5fd, CSurfaceInfos_5fe, CSurfaceInfos_5ff, CSurfaceInfos_600f, CSurfaceInfos_601, CSurfaceInfos_60f, CSurfaceInfos_62e, CSurfaceInfos_632, CSurfaceInfos_699, CSurfaceInfos_6df, CSurfaceInfos_749, CSurfaceInfos_c0c750, CSurfaceInfos_c7 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CSurfaceInfos {
public:
    int Func_5771b0(int surface);               // 0x5771b0  (from unit_6a51e0.cpp)
    bool Func_577010(int surface);              // 0x577010  (from TaskSimplePlayerOnFoot.cpp)
    int IsSeeThrough(int surface);              // 0x576e50 see-through  (from unit_40ff50.cpp)
    int IsShootThrough(int surface);            // 0x576e70 shoot-through  (from unit_40ff50.cpp)
    int IsAudioConcrete(int s);                 // 0x5771d0  (from AEPedAudioEntity.cpp)
    int IsAudioGrass(int s);                    // 0x5771f0  (from AEPedAudioEntity.cpp)
    int IsAudioSand(int s);                     // 0x577210  (from AEPedAudioEntity.cpp)
    int IsAudioGravel(int s);                   // 0x577230  (from AEPedAudioEntity.cpp)
    int IsAudioWater(int s);                    // 0x577250  (from AEPedAudioEntity.cpp)
    int Func_577270(int s);                     // 0x577270  (from AEPedAudioEntity.cpp)
    int IsAudioWood(int s);                     // 0x577290  (from AEPedAudioEntity.cpp)
    int IsAudioLongGrass(int s);                // 0x5772b0  (from AEPedAudioEntity.cpp)
    int IsAudioTile(int s);                     // 0x5772d0  (from AEPedAudioEntity.cpp)
    float GetAdhesiveLimit(void* colPoint);     // 0x5772f0  (from Physical.cpp); name: gta-reversed SurfaceInfos_c::GetAdhesiveLimit(CColPoint*) (table of both surfaces' adhesion groups)
    int Func_576df0(int surface);               // 0x576df0  (from Physical.cpp)
    int GetAdhesionGroup(int surface);          // 0x576d40  (from Physical.cpp); name: gta-reversed SurfaceInfos_c::GetAdhesionGroup (flags & 7; it returns eAdhesionGroup)
    int GetSurfaceIdFromName(const char* name); // 0x574070  (from ProcObjectMan.cpp)
    bool IsProcObjSurface1(int surface);        // 0x577170  (from unit_5f1820.cpp)
    bool IsProcObjSurface2(int surface);        // 0x577190  (from unit_5f1820.cpp)
    bool Func_576f10(int surface);              // 0x576f10  (from unit_5fc40e.cpp)
    bool Func_576f30(int surface);              // 0x576f30 glass (0x739f50: the windscreen triangles)
    bool Func_576e30(int s);                    // 0x576e30  (from Ped.cpp)
    bool Func_577050(int s);                    // 0x577050  (from Ped.cpp)
    bool Func_576f50(int s);                    // 0x576f50  (from Ped.cpp)
    bool Func_576ed0(int s);                    // 0x576ed0  (from Ped.cpp)
    bool Func_577030(int s);                    // 0x577030  (from Ped.cpp)
    int Func_576f70(int surface);               // 0x576f70  (from unit_62d160.cpp)
    int Func_576ef0(int surface);               // 0x576ef0  (from unit_62d160.cpp)
    int Func_576f90(int surface);               // 0x576f90  (from unit_6939c0.cpp)
    float GetWetMultiplier(int surface);        // 0x576d90 (wetGrip / 100 * WetRoads + 1)  (from Automobile.cpp); name: gta-reversed SurfaceInfos_c::GetWetMultiplier
    int GetSkidmarkType(int surface);           // 0x576dd0  (from Automobile.cpp); name: gta-reversed SurfaceInfos_c::GetSkidmarkType (flags >> 3 & 3)
    bool Func_576eb0(int surface);              // 0x576eb0  (from Automobile.cpp)
    int GetRoughness(int surface);              // 0x576fb0  (from Automobile.cpp); name: gta-reversed SurfaceInfos_c::GetRoughness (flags >> 23 & 3, drives pad vibration)
    void Func_577bb0();                         // 0x577bb0  (from unit_5d7270.cpp)
};
