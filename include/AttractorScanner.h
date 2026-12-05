#pragma once
// CAttractorScanner: the ped intelligence's attractor scanner (CPedIntelligence +0x18c +0x1c, the
// sub-object in src/unit_61bb76.cpp). Its size is 0x90 (gta-reversed AttractorScanner.h agrees on the
// size and on the offsets of field_18 and field_40; its field_68 is int there, the asm of Init and
// Func_61c250 proves float). The +0x4 CTaskTimer is not typed in this unit (unnamed).
class CEntity;
class CPed;
class CAttractorScanner {
public:
    __declspec(noinline) void Init();                                       // 0x61c1d0 zeroes the entity and effect lists, sets the ranges
    __declspec(noinline) void Func_61c250(char* fx, CEntity* e, CPed* ped); // 0x61c250 a candidate attractor effect
    void FindBest_61c410(char** fx, CEntity** e);                           // 0x61c410 the scripted shelter (type 4) when held, else the nearest
    void ScanList_61fa00(void** list, CPed* ped);                           // 0x61fa00 one sector list
    char pad_0[0x18];
    CEntity* field_18[10]; // +0x18 the entity per attractor type
    char* field_40[10];    // +0x40 the effect per attractor type
    float field_68[10];    // +0x68 the squared distance per type (ranges: 25, and 15 squared for the types 4 and 7)
};
typedef char CAttractorScanner_size_check[sizeof(CAttractorScanner) == 0x90 || sizeof(void*) != 4 ? 1 : -1];
