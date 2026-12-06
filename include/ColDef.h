#pragma once
// A collision file's slot in the pool at 0x9e055c (0x2c bytes). Name from gta-reversed (ColDef);
// layout from the code of the pool (src/Collision/unit_41b0e0.cpp).
struct CColDef {
    float left, bottom, right, top; // +0x0
    char pad_10[0x12];
    short minId, maxId; // +0x22: 0x7fff / -0x8000 until models are added
    short field_26;     // +0x26
    char field_28;      // +0x28 flag byte (code stores it as char; AddColSlot_41bed0 clears 4 bytes from here)
    char field_29;      // +0x29
    char procedural;    // +0x2a: procobj / proc_int*
    char interior;      // +0x2b: interior files (int_*, gen_int*, savehous, ...)
};
typedef char CColDef_size_check[sizeof(CColDef) == 0x2c || sizeof(void*) != 4 ? 1 : -1];
