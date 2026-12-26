#pragma once
// A collision file's slot in the pool at 0x9e055c (0x2c bytes)..
// The layout comes from the code of the pool (Collision/ColStore.cpp).
struct CColDef {
    float left, bottom, right, top; // +0x0
    char pad_10[0x12];
    short minId, maxId; // +0x22: 0x7fff / -0x8000 until models are added
    short refCount;     // +0x26;
    char loaded;      // +0x28 flag byte (code stores it as char; AddColSlot_41bed0 clears 4 bytes from here);
    char required;      // +0x29;
    char procedural;    // +0x2a: procobj / proc_int*
    char interior;      // +0x2b: interior files (int_*, gen_int*, savehous, ...)
};
typedef char CColDef_size_check[sizeof(CColDef) == 0x2c || sizeof(void*) != 4 ? 1 : -1];
