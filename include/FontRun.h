#pragma once
// A text run's font state (0x30 bytes): the header of a queued string (buffer 0xcd1c58) and the state at 0xcd2078.
// Fields by offset; names from behaviour.
struct CFontRun {
    CFontRun& Copy(const CFontRun* src); // 0x7365e0 field by field
    int field_0;                // +0x0 copied by Copy; no other code reads or writes it
    float x, y;                 // +0x4
    float scaleX, scaleY;       // +0xc
    unsigned char color[4];     // +0x14
    float spacing;              // +0x18: extra width of a space (justified lines)
    float slant;                // +0x1c
    float slantRefX, slantRefY; // +0x20
    unsigned char isShadow;     // +0x28
    unsigned char charSet;      // +0x29
    unsigned char proportional; // +0x2a
    char pad_2b;
    short style;      // +0x2c
    signed char edge; // +0x2e
    char pad_2f;
};
typedef char CFontRun_size_check[sizeof(CFontRun) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
extern CFontRun gRunState_cd2078; // 0xcd2078: run being drawn
