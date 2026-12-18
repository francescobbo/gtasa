#pragma once
// CIdList: shared class of the units' copies CIdList_4083, CIdList_40b, CIdList_40c4, CIdList_40c6, CIdList_40f, CIdList_422, CIdList_426, CIdList_431, CIdList_5d3, CIdList_62f, CIdList_62f590, CIdList_f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CIdList {
public:
    int CountMembers();            // 0x62f660  (from Streaming.cpp)
    int ChooseModel(char a, char b); // 0x62f680  (from CarCtrl.cpp; the asm reads both as bytes)
    int PickLeastUsedModel(int a);        // 0x62f910  (from Entity/Vehicle/CarRoadLinks.cpp)
    void Clear();                  // 0x62f590  (from FileLoader.cpp)
    void Add(short id);            // 0x62f5d0 first free (negative) slot
    void Remove(int id);           // 0x62f600
    int Get(int i);                // 0x62f650
    void SortByUsage();            // 0x62f890
    short ids[23];                 // +0x0 model ids, a negative one ends the list (the original object is 0x2e bytes, used in arrays)
};
typedef char CIdList_size_check[sizeof(CIdList) == 0x2e || sizeof(void*) != 4 ? 1 : -1];
extern CIdList gGangCars[11]; // 0xc9bd80
