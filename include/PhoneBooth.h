#pragma once
#include "Vector.h"

class CEntity;
// CPhoneBooth: one 0x34-byte record of CPhoneBoothList (the table is filled by 0x458560: a pool object whose
// model id (+0x22) is the one GetModelId_4cfa50("phonebooth1") returns, FileLoader.cpp:1060). Name ours.
// Offsets are the record's own (table + 8 + i * 0x34).
class CPhoneBooth {
public:
    CPhoneBooth();  // 0x4582c0 (empty; the static initializer of g_9ef608 calls it)
    ~CPhoneBooth(); // 0x4582d0 (empty)
    CVector pos;      // +0x0 position copied from the object (0x458560); x, y read by 0x4582f0 / 0x458340 / 0x458620
    const char* field_c;  // +0xc  six message texts set by 0x458420 / 0x458470 (a1..a6); 0x458160 prints the non-null ones
    const char* field_10; // +0x10
    const char* field_14; // +0x14
    const char* field_18; // +0x18
    const char* field_1c; // +0x1c
    const char* field_20; // +0x20
    unsigned int field_24; // +0x24 a time: 0x4586d0 compares gTimeMs with it (state 8 times out after 60 s)
    CEntity* object;  // +0x28 the pool object (0x458560 stores it; 0x4586d0 reads it as a CEntity: m_rwObject, UpdateRwFrame)
    int state;        // +0x2c 3, 4 or 5 (set by 0x458340 / 0x458420 / 0x458470); 6, 7 or 8 read by 0x4584c0
    unsigned char field_30; // +0x30 0x4586d0 sets it to 1 when the player is within 80 m and to 0 beyond 100 m
    char pad_31[3];         // +0x31
};
typedef char CPhoneBooth_size_check[sizeof(CPhoneBooth) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
extern CPhoneBooth g_9ef608[50]; // 0x9ef608 (static initializer 0x8994d0: 50 records of 0x34 with 0x4582c0 / 0x4582d0)

// CPhoneBoothList: the table 0x458560 fills (count at +0, records from +8). Its global address is not proven.
class CPhoneBoothList {
public:
    void Func_458420(int a0, const char* a1, const char* a2, const char* a3, const char* a4, const char* a5, const char* a6); // 0x458420
    void Func_458470(int a0, const char* a1, const char* a2, const char* a3, const char* a4, const char* a5, const char* a6); // 0x458470
    bool Func_4584c0(int a0);                                                 // 0x4584c0
    bool Func_4582f0(float x, float y, float unused);                         // 0x4582f0 ret 0xc: third arg never read
    int Func_458340(float x, float y);                                        // 0x458340
    int Func_458620(const float* pos);                                        // 0x458620 nearest free record to pos (2d)
    void Func_458560();                                                       // 0x458560 fills the table from the building pool
    char Func_458500(int a0);                                                 // 0x458500 record a0 is the current one (0x9ef5f0)
    void Func_4586d0();                                                       // 0x4586d0
    int count;                                                                // +0x0 number of records (0x458560 sets it; the loops of 0x4582f0 / 0x458340 / 0x458620 run to it)
    int firstFree;                                                            // +0x4 index of the first record not yet taken (0x458340 takes it, then increments)
    CPhoneBooth booths[1];                                                    // +0x8 records, array of unknown bound (as the placeholders had)
};

// declared for the units that call them (tools/declhome.py --move)
class CAnimBlendAssociation;
extern unsigned int g_9ef5f4;                // 0x9ef5f4

// declared for the units that call them (tools/declhome.py --move)
class CAnimBlendAssociation;
void Func_458160(CAnimBlendAssociation* assoc, void* data); // 0x458160
int Func_458cd0(int slot);                                                                                  // 0x458cd0
void PhoneAnimFinishCB(CAnimBlendAssociation* assoc, void* data); // 0x458260
