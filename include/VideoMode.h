#pragma once
// One video mode of the display subsystem (the list the 0x827500 / 0x827530 pair reads). flags & 1: fullscreen (exclusive).
// The same six ints as CVideoMode_763d50 (Camera_763d50.h, another unit's copy).
struct CVideoMode {
    int width, height, depth, flags, refRate, format;
};
