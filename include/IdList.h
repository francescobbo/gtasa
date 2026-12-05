#pragma once
// CIdList: shared class of the units' copies CIdList_4083, CIdList_40b, CIdList_40c4, CIdList_40c6, CIdList_40f, CIdList_422, CIdList_426, CIdList_431, CIdList_5d3, CIdList_62f, CIdList_62f590, CIdList_f (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CIdList {
public:
    int CountMembers();            // 0x62f660  (from Streaming.cpp)
    int ChooseModel(char a, char b); // 0x62f680  (from CarCtrl.cpp; the asm reads both as bytes)
    int Func_62f910(int a);        // 0x62f910  (from unit_427520.cpp)
    void Clear();                  // 0x62f590  (from unit_5cddb0.cpp)
};
