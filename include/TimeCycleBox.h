#pragma once
// CTimeCycleBox: a time cycle box (0x28 bytes; the table at 0xc0f758, count at 0xc0f690; AddTimeCycleBox 0x578960).
// Name and field roles from gta-reversed (CTimeCycleBox); offsets from the matched code.
struct CTimeCycleBox {
    float box[6];               // +0x00 min / max corners
    short farClip;              // +0x18
    unsigned char lodDistMult;  // +0x1a lod distance multiplier byte
    char pad_1b;                // +0x1b
    int extraColour;            // +0x1c
    float strength;             // +0x20
    float falloff;              // +0x24
};
typedef char CTimeCycleBox_size_check[sizeof(CTimeCycleBox) == 0x28 || sizeof(void*) != 4 ? 1 : -1];
