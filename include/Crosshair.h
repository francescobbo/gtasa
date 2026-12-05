#pragma once
// name from behaviour (0x561a10 moves a crosshair by the pad and fires a camera weapon through it): the record at CPlayerInfo +0x158
class CPad;
struct CCrosshair {
    char on;     // +0x0
    float x, y;  // +0x4 (padded), +0x8
    void Func_561a10(int player, CPad* pad); // 0x561a10
};
