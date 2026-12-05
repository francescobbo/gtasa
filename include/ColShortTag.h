#pragma once

// name inferred: tag byte 1 or 2 with a short at +8 / +0xa; no caller
class CColShortTag {
public:
    bool Func_410550(short a0);
    bool Func_410570(short a0);
    char field_0; // +0x0
    char pad_1[0x7];
    short field_8; // +0x8
    short field_a; // +0xa
};
