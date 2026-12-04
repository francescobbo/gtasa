// StaticObjects.h: placeholder classes of global objects that are known only from their static
// initializers (ctor/dtor addresses and element sizes from the eh vector constructor iterator calls).
// Names: CStatic_<ctor> (CStatic_d<dtor> without a ctor, CStaticE_<initializer> for an object whose
// dtor is empty and whose address the initializer does not show). Fields: what the ctor stores.
#pragma once

struct CStatic_444ba0 { // 0x1c bytes
    CStatic_444ba0();   // 0x444ba0
    ~CStatic_444ba0();  // 0x443df0
    char pad_0[0x14];
    short field_14; // +0x14
    char pad_16[0x2];
    int field_18; // +0x18
};
typedef char CStatic_444ba0_size_check[sizeof(CStatic_444ba0) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_4582c0 { // 0x34 bytes
    CStatic_4582c0();   // 0x4582c0
    ~CStatic_4582c0();  // 0x4582d0
    char pad_0[0x34];
};
typedef char CStatic_4582c0_size_check[sizeof(CStatic_4582c0) == 0x34 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_468670 { // 0x44 bytes
    CStatic_468670();   // 0x468670
    ~CStatic_468670();  // 0x468680
    char pad_0[0x44];
};
typedef char CStatic_468670_size_check[sizeof(CStatic_468670) == 0x44 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_468690 { // 0x3c bytes
    CStatic_468690();   // 0x468690
    ~CStatic_468690();  // 0x4686a0
    char pad_0[0x3c];
};
typedef char CStatic_468690_size_check[sizeof(CStatic_468690) == 0x3c || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_756970 { // 0x4 bytes
    CStatic_756970();   // 0x756970
    ~CStatic_756970();  // 0x757d70
    int field_0;        // +0x0
};
typedef char CStatic_756970_size_check[sizeof(CStatic_756970) == 0x4 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_4b02e0 {
    CStatic_4b02e0();  // 0x4b02e0
    ~CStatic_4b02e0(); // 0x4b02f0
    int field_0;       // +0x0
    int field_4;       // +0x4
    int field_8;       // +0x8
};

struct CStatic_4b3850 {                                    // 0xc bytes
    CStatic_4b3850();                                      // 0x4b3850
    ~CStatic_4b3850();                                     // 0x4ba3f0
    void Flush();                                          // 0x4b3870 the same as the dtor
    void Set(class CPed* ped, class CEvent* e, int delay); // 0x4b38b0 the event for the ped after delay ms
    void Process();                                        // 0x4b38e0 the event into the ped's event group once due
    int field_0;                                           // +0x0
    int field_4;                                           // +0x4
    int field_8;                                           // +0x8
};
typedef char CStatic_4b3850_size_check[sizeof(CStatic_4b3850) == 0xc || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_4b3b40 {                                           // 0x10 bytes
    CStatic_4b3b40();                                             // 0x4b3b40
    ~CStatic_4b3b40();                                            // 0x4ba440
    void Flush();                                                 // 0x4b3b60 the same as the dtor
    void Set(class CPed* ped, int a, class CEvent* e, int delay); // 0x4b3ba0
    void Process();                                               // 0x4ba480 a group event with a clone of the event for the ped's group once due
    int field_0;                                                  // +0x0
    int field_4;                                                  // +0x4 (0x4b3ba0)
    int field_8;                                                  // +0x8
    int field_c;                                                  // +0xc
};
typedef char CStatic_4b3b40_size_check[sizeof(CStatic_4b3b40) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

// Provisional: audio unit emits only destructor registration and an empty destructor.
struct CAudioHardwareLifetimeAnchor {
    ~CAudioHardwareLifetimeAnchor() {}
};

// Provisional: collision audio emits destructor registration for an otherwise unknown object.
struct CCollisionAudioLifetimeAnchor {
    ~CCollisionAudioLifetimeAnchor() {}
};

struct CStatic_4ee150 { // 0x1c bytes
    CStatic_4ee150();   // 0x4ee150
    ~CStatic_4ee150();  // 0x4ee160
    char pad_0[0x1c];
};
typedef char CStatic_4ee150_size_check[sizeof(CStatic_4ee150) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

struct CStaticE_89a1d0 {
    ~CStaticE_89a1d0() {}
};

struct CStatic_d5b1130 {
    ~CStatic_d5b1130(); // 0x5b1130
};

struct CStaticE_89abe0 {
    ~CStaticE_89abe0() {}
};

struct CStaticE_89abf0 {
    ~CStaticE_89abf0() {}
};

struct CStatic_d55f9b0 {
    ~CStatic_d55f9b0();         // 0x55f9b0
    int matrixLinks[0x1fc / 4]; // size from CMatrixLinkList
};

struct CStaticE_89ad80 {
    ~CStaticE_89ad80() {}
};

// two pointer lists whose destructors (0x567ec0 single, 0x567f20 double) free their nodes
struct CStaticSingleList_57c {
    void Flush(); /* 0x567ec0 */
    ~CStaticSingleList_57c() { Flush(); }
    int head;
};
struct CStaticDoubleList_57c {
    void Flush(); /* 0x567f20 */
    ~CStaticDoubleList_57c() { Flush(); }
    int head;
};
struct CStatic_57d240 {            // 0x8 bytes
    CStatic_57d240();              // 0x57d240
    ~CStatic_57d240();             // 0x57c320
    CStaticSingleList_57c field_0; // +0x0
    CStaticDoubleList_57c field_4; // +0x4
};
typedef char CStatic_57d240_size_check[sizeof(CStatic_57d240) == 0x8 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_440de0 { // 0x4 bytes
    CStatic_440de0();   // 0x440de0
    ~CStatic_440de0();  // 0x440b70
    int field_0;        // +0x0
};
typedef char CStatic_440de0_size_check[sizeof(CStatic_440de0) == 0x4 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_d567f20 {
    ~CStatic_d567f20(); // 0x567f20
};

struct CStatic_468200 { // 0x4 bytes
    CStatic_468200();   // 0x468200
    ~CStatic_468200();  // 0x43f6b0
    char pad_0[0x4];
};
typedef char CStatic_468200_size_check[sizeof(CStatic_468200) == 0x4 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_5b3c50 { // 0x20 bytes
    CStatic_5b3c50();   // 0x5b3c50
    ~CStatic_5b3c50();  // 0x5b3c60
    short field_0;      // +0x0
    char pad_2[0x6];
    int field_8; // +0x8
    char pad_c[0x14];
};
typedef char CStatic_5b3c50_size_check[sizeof(CStatic_5b3c50) == 0x20 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_541ba0 {
    CStatic_541ba0();  // 0x541ba0
    ~CStatic_541ba0(); // 0x541bf0
    int field_0;       // +0x0
    int field_4;       // +0x4
    int field_8;       // +0x8
    bool ownsMemory;   // +0xc, set by 0x541bb0
};

struct CStatic_4d7f70 {
    CStatic_4d7f70();  // 0x4d7f70
    ~CStatic_4d7f70(); // 0x4d8330
    int field_0;       // +0x0
    int field_4;       // +0x4
    int field_8;       // +0x8
    int field_c;       // +0xc
    int field_10;      // +0x10
};

struct CStaticE_89b900 {
    ~CStaticE_89b900() {}
};

struct CStatic_5f6f70 { // 0x54 bytes
    CStatic_5f6f70();   // 0x5f6f70
    ~CStatic_5f6f70();  // 0x5f6f80
    char pad_0[0x54];
};
typedef char CStatic_5f6f70_size_check[sizeof(CStatic_5f6f70) == 0x54 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_5f6f50 { // 0x14 bytes
    CStatic_5f6f50();   // 0x5f6f50
    ~CStatic_5f6f50();  // 0x5f6f60
    char pad_0[0x14];
};
typedef char CStatic_5f6f50_size_check[sizeof(CStatic_5f6f50) == 0x14 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_5fa520 { // 0x10 bytes
    CStatic_5fa520();   // 0x5fa520
    ~CStatic_5fa520();  // 0x5fa540
    char field_0;       // +0x0
    char pad_1[0x3];
    int field_4; // +0x4
    int field_8; // +0x8
    int field_c; // +0xc
};
typedef char CStatic_5fa520_size_check[sizeof(CStatic_5fa520) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_624cb0 { // 0x14 bytes
    CStatic_624cb0();   // 0x624cb0
    ~CStatic_624cb0();  // 0x624c60
    int field_0;        // +0x0
    int field_4;        // +0x4
    int field_8;        // +0x8
    int field_c;        // +0xc
    int field_10;       // +0x10
};
typedef char CStatic_624cb0_size_check[sizeof(CStatic_624cb0) == 0x14 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_650e00 { // 0x10 bytes
    CStatic_650e00();   // 0x650e00
    ~CStatic_650e00();  // 0x650e10
    int field_0;        // +0x0
    char pad_4[0x8];
    int field_c; // +0xc
};
typedef char CStatic_650e00_size_check[sizeof(CStatic_650e00) == 0x10 || sizeof(void*) != 4 ? 1 : -1];

struct CStaticE_89c140 {
    ~CStaticE_89c140() {}
};

struct CStatic_729e20 { // 0x24 bytes
    CStatic_729e20();   // 0x729e20
    ~CStatic_729e20();  // 0x729690
    int field_0;        // +0x0
    int field_4;        // +0x4
    int field_8;        // +0x8
    int field_c;        // +0xc
    int field_10;       // +0x10
    int field_14;       // +0x14
    int field_18;       // +0x18
    int field_1c;       // +0x1c
    char field_20;      // +0x20
    char pad_21[0x3];
};
typedef char CStatic_729e20_size_check[sizeof(CStatic_729e20) == 0x24 || sizeof(void*) != 4 ? 1 : -1];

struct CStaticE_89ca50 {
    ~CStaticE_89ca50() {}
};

struct CStaticE_89ca60 {
    ~CStaticE_89ca60() {}
};

struct CStaticE_89cae0 {
    ~CStaticE_89cae0() {}
};

struct CStaticE_89caf0 {
    ~CStaticE_89caf0() {}
};

struct CStatic_738330 {  // 0x70 bytes
    CStatic_738330();    // 0x738330
    ~CStatic_738330();   // 0x738340
    void Update();       // 0x738470 (the matrix rows spun, falls to the ground z)
    void Render();       // 0x738e50 (into the temp Im3D batches; was declared on CFire)
    char pad_0[0x40];    // a CMatrix (the dtor destroys one): rows +0x0, +0x10, +0x20, position +0x30
    int field_40;        // +0x40
    int field_44;        // +0x44
    float speed[3];      // +0x48
    float spin[3];       // +0x54
    unsigned startTime;  // +0x60
    float groundZ;       // +0x64
    float field_68;      // +0x68 size
    unsigned char shape; // +0x6c one of the 5 light shapes (0x94d078, 0x18 each)
    char active;         // +0x6d
    char field_6e;       // +0x6e
    char slow;           // +0x6f slowed fall, no particles on landing
};
typedef char CStatic_738330_size_check[sizeof(CStatic_738330) == 0x70 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_74d320 { // 0xa0 bytes
    CStatic_74d320();   // 0x74d320
    ~CStatic_74d320();  // 0x74d330
    char pad_0[0x40];
    int field_40; // +0x40
    int field_44; // +0x44
    char pad_48[0x58];
};
typedef char CStatic_74d320_size_check[sizeof(CStatic_74d320) == 0xa0 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_7586c0 { // 0x1c bytes
    CStatic_7586c0();   // 0x7586c0
    ~CStatic_7586c0();  // 0x7586d0
    char pad_0[0x1c];
};
typedef char CStatic_7586c0_size_check[sizeof(CStatic_7586c0) == 0x1c || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_775d80 { // 0x2c bytes
    CStatic_775d80();   // 0x775d80
    ~CStatic_775d80();  // 0x775d90
    char pad_0[0x2c];
};
typedef char CStatic_775d80_size_check[sizeof(CStatic_775d80) == 0x2c || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_7771b0 { // 0x70 bytes
    CStatic_7771b0();   // 0x7771b0
    ~CStatic_7771b0();  // 0x7771c0
    char pad_0[0x70];
};
typedef char CStatic_7771b0_size_check[sizeof(CStatic_7771b0) == 0x70 || sizeof(void*) != 4 ? 1 : -1];

struct CStatic_762fc0 {
    CStatic_762fc0(); // 0x762fc0
    int field_0;      // +0x0
};

struct CStaticE_89d130 {
    ~CStaticE_89d130() {}
};
