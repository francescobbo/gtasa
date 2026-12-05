#pragma once
// A registered wind source (gta-reversed: CWindModifiers' tWindModifier; the layout is from 0x75ef10 / 0x75efd0):
// a position, a type (1: pushes in 0x75efd0) and a strength; 0xd0d110 holds 16 of them, the count is at 0xd0d108.
struct tWindModifier {
    float x, y, z;  // +0x0
    int type;       // +0xc
    float strength; // +0x10
};
typedef char tWindModifier_size_check[sizeof(tWindModifier) == 0x14 || sizeof(void*) != 4 ? 1 : -1];
extern tWindModifier gWindModifiers_d0d110[16]; // 0xd0d110
