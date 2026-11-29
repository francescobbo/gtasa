#pragma once
struct CVector;
// CPathFind: shared class of the units' copies CPathFind_408, CPathFind_40d, CPathFind_40f, CPathFind_40f8, CPathFind_431d, CPathFind_451, CPathFind_456, CPathFind_46a7, CPathFind_562, CPathFind_57f, CPathFind_5d7, CPathFind_693, CPathFind_699, CPathFind_b3 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
class CPathFind {
public:
    void Func_4512c0(float x0, float x1, float y0, float y1, int a4); // 0x4512c0 (from Object.cpp)
    void Func_456ce0(float a0, float a1, float a2, float a3, float a4, float a5, int a6, int a7); // 0x456ce0  (from unit_47a1b1.cpp)
    void UnLoadNodes(int area); // 0x4509e0  (from unit_4071e0.cpp)
    void LoadNodes(void* stream, int area); // 0x456780  (from unit_4071e0.cpp)
    void LoadSceneForPathNodes(float x, float y, float z); // 0x451780  (from unit_4071e0.cpp)
    int ColumnFromCoordinate(float x); // 0x4511f0  (from unit_44a000.cpp)
    int RowFromCoordinate(float y); // 0x451220  (from unit_44a000.cpp)
    void Init();                  // 0x4509d0  (from unit_5d7270.cpp)
    CVector* Func_454540(CVector* out, int node, unsigned short seed); // 0x454540  (from unit_693738.cpp)
    static bool __stdcall Func_450b10(int nodeA, int nodeB);   // 0x450b10 (stdcall, never reads ecx)  (from unit_6939c0.cpp)
    void Func_4564e0(int a, CVector* from, CVector* to, int* lastNode, int* route); // 0x4564e0 a node route  (from unit_6939c0.cpp)
    char Func_4549a0(CVector pos, float radius); // 0x4549a0  (from unit_4071e0.cpp)
    void Func_4557c0(int a, CVector pos, int* prevNode, int* curNode, unsigned char dir, unsigned char* outDir); // 0x4557c0  (from unit_693530.cpp)
    float ColumnMin(int column); // 0x451250  (from unit_427520.cpp)
    float RowMin(int row); // 0x451270  (from unit_427520.cpp)
    int* FindNodeClosestToCoors_453020(int* out, CVector pos, unsigned char type, float maxDist, bool a, bool b, bool c, bool d, bool e); // 0x453020 (the node address, a 4-byte class, by hidden pointer)
    CVector* NodeCoors_454110(CVector* out, int node, bool* ok); // 0x454110
    bool Func_5ef120(); // 0x5ef120 save the +0x3568 records
    bool Func_5ef160(); // 0x5ef160 load them
    char pad_0[0x3568];
    int field_3568;                 // +0x3568 count of the 0x1c-byte records at +0x356c
    char field_356c[1][0x1c];       // +0x356c (length unknown)
};
