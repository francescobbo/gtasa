#pragma once
// CAcquaintance: shared class of the units' copies CAcquaintance_470, CAcquaintance_625 (tools/promote.py).
// Members: what tools/mergetype.py folded in from those copies, each noted with its source. The name
// is the stem the copies' authors chose (from behaviour); the size is open: fields are added as copies show them.
// The CPed member at +0x4e0 (Ped.h m_acquaintance) is this class; its methods are defined in Entity/Ped/PedScriptedTaskRecordData.cpp.
class CAcquaintance {
public:
    CAcquaintance() { // 0x6254c0
        for (int i = 0; i < 5; i++)
            m_bits[i] = 0;
    }
    ~CAcquaintance();                               // 0x6250e0 (empty; the array new / delete[] call it per element)
    unsigned GetAcquaintances(int how);            // 0x625320 the bits of relation how (respect, like, neutral, dislike, hate)
    void SetAcquaintances(int how, unsigned bits);  // 0x625310
    void SetAsAcquaintance(int how, unsigned bits); // 0x625800
    void ClearAsAcquaintance(int a0, int a1);               // 0x625330 clears the bits a1 of m_bits[a0] (by behaviour)
    int ClearAcquaintances(int a0);                        // 0x625350 m_bits[a0] = 0, returns a0 (by behaviour)
    unsigned m_bits[5];                             // +0x0 (0x14 per ped type at *0xc98f80)
};
typedef char CAcquaintance_size_check[sizeof(CAcquaintance) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
extern CAcquaintance* gPedTypes; // 0xc98f80 one record of 0x14 per ped type
CAcquaintance* GetPedDecisionMaker(int pedType); // 0x625370 the ped type's record of gPedTypes

// declared for the units that call them (tools/declhome.py --move)
void InitPedRelations();        // 0x6258b0
void ShutdownPedType();                        // 0x6254e0
