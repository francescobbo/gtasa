#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>

// Unit 0x7773a0-0x777f30 (split from platform/unit_70a21d.cpp; start: low objmap boundary, behaviour agrees): keyboard.
void* GetPad(int i);        // 0x550530
extern char gKeyNew[0x270]; // 0xc00050: new keyboard state
extern char g_c007a0;       // 0xc007a0: debug pad on the keyboard

// keyboard down event: sets the key's word in the new keyboard state 0xc00050 (F keys at +0,
// characters at +0x18, the rest by the table); with the debug flag 0xc007a0, keys also drive pad 2.
// 0x7773a0
int KeyboardDown_7773a0(int* event) {
    GetPad(0);
    CPad* pad1 = (CPad*)((char*)GetPad(1));
    int key = *event;
    if (key == 0x420)
        return 1;
    switch (key) {
        case 0x3e9:
        case 0x3ea:
        case 0x3eb:
        case 0x3ec:
        case 0x3ed:
        case 0x3ee:
        case 0x3ef:
        case 0x3f0:
        case 0x3f1:
        case 0x3f2:
        case 0x3f3:
        case 0x3f4:
            *(short*)(gKeyNew + (key - 0x3e9) * 2) = 255;
            break;
        case 0x3e8:
            *(short*)(gKeyNew + 0x218) = 255;
            break;
        case 0x3f5:
            *(short*)(gKeyNew + 0x21a) = 255;
            break;
        case 0x3f6:
            *(short*)(gKeyNew + 0x21c) = 255;
            break;
        case 0x3f7:
            *(short*)(gKeyNew + 0x21e) = 255;
            break;
        case 0x3f8:
            *(short*)(gKeyNew + 0x220) = 255;
            break;
        case 0x3f9:
            *(short*)(gKeyNew + 0x222) = 255;
            break;
        case 0x3fa:
            *(short*)(gKeyNew + 0x224) = 255;
            break;
        case 0x3fb:
            *(short*)(gKeyNew + 0x226) = 255;
            break;
        case 0x3fc:
            *(short*)(gKeyNew + 0x228) = 255;
            break;
        case 0x3fd:
            *(short*)(gKeyNew + 0x22a) = 255;
            break;
        case 0x3fe:
            *(short*)(gKeyNew + 0x22c) = 255;
            break;
        case 0x3ff:
            *(short*)(gKeyNew + 0x234) = 255;
            break;
        case 0x400:
            *(short*)(gKeyNew + 0x236) = 255;
            break;
        case 0x401:
            *(short*)(gKeyNew + 0x23a) = 255;
            break;
        case 0x402:
            *(short*)(gKeyNew + 0x238) = 255;
            break;
        case 0x403:
            *(short*)(gKeyNew + 0x23e) = 255;
            break;
        case 0x404:
            *(short*)(gKeyNew + 0x240) = 255;
            break;
        case 0x405:
            *(short*)(gKeyNew + 0x242) = 255;
            break;
        case 0x406:
            *(short*)(gKeyNew + 0x244) = 255;
            break;
        case 0x407:
            *(short*)(gKeyNew + 0x246) = 255;
            break;
        case 0x408:
            *(short*)(gKeyNew + 0x248) = 255;
            break;
        case 0x409:
            *(short*)(gKeyNew + 0x232) = 255;
            break;
        case 0x40a:
            *(short*)(gKeyNew + 0x24a) = 255;
            break;
        case 0x40b:
            *(short*)(gKeyNew + 0x24c) = 255;
            break;
        case 0x40c:
            *(short*)(gKeyNew + 0x24e) = 255;
            break;
        case 0x40d:
            *(short*)(gKeyNew + 0x250) = 255;
            break;
        case 0x40e:
            *(short*)(gKeyNew + 0x252) = 255;
            break;
        case 0x40f:
            *(short*)(gKeyNew + 0x23c) = 255;
            break;
        case 0x410:
            *(short*)(gKeyNew + 0x22e) = 255;
            break;
        case 0x411:
            *(short*)(gKeyNew + 0x230) = 255;
            break;
        case 0x412:
            *(short*)(gKeyNew + 0x254) = 255;
            break;
        case 0x413:
            *(short*)(gKeyNew + 0x256) = 255;
            break;
        case 0x414:
            *(short*)(gKeyNew + 0x258) = 255;
            break;
        case 0x415:
            *(short*)(gKeyNew + 0x25a) = 255;
            break;
        case 0x416:
            *(short*)(gKeyNew + 0x25c) = 255;
            break;
        case 0x417:
            *(short*)(gKeyNew + 0x25e) = 255;
            break;
        case 0x418:
            *(short*)(gKeyNew + 0x260) = 255;
            break;
        case 0x419:
            *(short*)(gKeyNew + 0x262) = 255;
            break;
        case 0x41a:
            *(short*)(gKeyNew + 0x264) = 255;
            break;
        case 0x41b:
            *(short*)(gKeyNew + 0x266) = 255;
            break;
        case 0x41c:
            *(short*)(gKeyNew + 0x268) = 255;
            break;
        case 0x41d:
            *(short*)(gKeyNew + 0x26a) = 255;
            break;
        case 0x41e:
            *(short*)(gKeyNew + 0x26c) = 255;
            break;
        case 0x41f:
            *(short*)(gKeyNew + 0x26e) = 255;
            break;
        default:
            if (key < 0xff)
                *(short*)(gKeyNew + 0x18 + key * 2) = 255;
            break;
    }
    if (g_c007a0) {
        if (key == 0x44) {
            *(short*)((char*)(char*)pad1 + 0x78) = 128;
            return 1;
        }
        if (key == 0x41) {
            *(short*)((char*)(char*)pad1 + 0x78) = -128;
            return 1;
        }
        if (key == 0x57) {
            *(short*)((char*)(char*)pad1 + 0x7a) = 128;
            return 1;
        }
        if (key == 0x53) {
            *(short*)((char*)(char*)pad1 + 0x7a) = -128;
            return 1;
        }
        if (key == 0x4a) {
            *(short*)((char*)(char*)pad1 + 0x7c) = 128;
            return 1;
        }
        if (key == 0x47) {
            *(short*)((char*)(char*)pad1 + 0x7c) = -128;
            return 1;
        }
        if (key == 0x59) {
            *(short*)((char*)(char*)pad1 + 0x7e) = 128;
            return 1;
        }
        if (key == 0x48) {
            *(short*)((char*)(char*)pad1 + 0x7e) = -128;
            return 1;
        }
        if (key == 0x5a) {
            *(short*)((char*)(char*)pad1 + 0x80) = 255;
            return 1;
        }
        if (key == 0x58) {
            *(short*)((char*)(char*)pad1 + 0x82) = 255;
            return 1;
        }
        if (key == 0x43) {
            *(short*)((char*)(char*)pad1 + 0x84) = 255;
            return 1;
        }
        if (key == 0x56) {
            *(short*)((char*)(char*)pad1 + 0x86) = 255;
            return 1;
        }
        if (key == 0x4f) {
            *(short*)((char*)(char*)pad1 + 0x88) = 255;
            return 1;
        }
        if (key == 0x4c) {
            *(short*)((char*)(char*)pad1 + 0x8a) = 255;
            return 1;
        }
        if (key == 0x4b) {
            *(short*)((char*)(char*)pad1 + 0x8c) = 255;
            return 1;
        }
        if (key == 0x3b) {
            *(short*)((char*)(char*)pad1 + 0x8e) = 255;
            return 1;
        }
        if (key == 0x42) {
            *(short*)((char*)(char*)pad1 + 0x90) = 255;
            return 1;
        }
        if (key == 0x4e) {
            *(short*)((char*)(char*)pad1 + 0x92) = 255;
            return 1;
        }
        if (key == 0x4d) {
            *(short*)((char*)(char*)pad1 + 0x94) = 255;
            return 1;
        }
        if (key == 0x2c) {
            *(short*)((char*)(char*)pad1 + 0x96) = 255;
            return 1;
        }
        if (key == 0x2e) {
            *(short*)((char*)(char*)pad1 + 0x98) = 255;
            return 1;
        }
        if (key == 0x2f) {
            *(short*)((char*)(char*)pad1 + 0x9a) = 255;
            return 1;
        }
        if (key == 0x417) {
            *(short*)((char*)(char*)pad1 + 0x9c) = 255;
            return 1;
        }
        if (key == 0x41a) {
            *(short*)((char*)(char*)pad1 + 0x9e) = 255;
            return 1;
        }
    }
    return 1;
}

// keyboard up event: sets the key's word in the new keyboard state 0xc00050 (F keys at +0,
// characters at +0x18, the rest by the table); with the debug flag 0xc007a0, keys also drive pad 2.
// 0x7779e0
int KeyboardUp_7779e0(int* event) {
    GetPad(0);
    CPad* pad1 = (CPad*)((char*)GetPad(1));
    int key = *event;
    if (key == 0x420)
        return 1;
    switch (key) {
        case 0x3e9:
        case 0x3ea:
        case 0x3eb:
        case 0x3ec:
        case 0x3ed:
        case 0x3ee:
        case 0x3ef:
        case 0x3f0:
        case 0x3f1:
        case 0x3f2:
        case 0x3f3:
        case 0x3f4:
            *(short*)(gKeyNew + (key - 0x3e9) * 2) = 0;
            break;
        case 0x3e8:
            *(short*)(gKeyNew + 0x218) = 0;
            break;
        case 0x3f5:
            *(short*)(gKeyNew + 0x21a) = 0;
            break;
        case 0x3f6:
            *(short*)(gKeyNew + 0x21c) = 0;
            break;
        case 0x3f7:
            *(short*)(gKeyNew + 0x21e) = 0;
            break;
        case 0x3f8:
            *(short*)(gKeyNew + 0x220) = 0;
            break;
        case 0x3f9:
            *(short*)(gKeyNew + 0x222) = 0;
            break;
        case 0x3fa:
            *(short*)(gKeyNew + 0x224) = 0;
            break;
        case 0x3fb:
            *(short*)(gKeyNew + 0x226) = 0;
            break;
        case 0x3fc:
            *(short*)(gKeyNew + 0x228) = 0;
            break;
        case 0x3fd:
            *(short*)(gKeyNew + 0x22a) = 0;
            break;
        case 0x3fe:
            *(short*)(gKeyNew + 0x22c) = 0;
            break;
        case 0x3ff:
            *(short*)(gKeyNew + 0x234) = 0;
            break;
        case 0x400:
            *(short*)(gKeyNew + 0x236) = 0;
            break;
        case 0x401:
            *(short*)(gKeyNew + 0x23a) = 0;
            break;
        case 0x402:
            *(short*)(gKeyNew + 0x238) = 0;
            break;
        case 0x403:
            *(short*)(gKeyNew + 0x23e) = 0;
            break;
        case 0x404:
            *(short*)(gKeyNew + 0x240) = 0;
            break;
        case 0x405:
            *(short*)(gKeyNew + 0x242) = 0;
            break;
        case 0x406:
            *(short*)(gKeyNew + 0x244) = 0;
            break;
        case 0x407:
            *(short*)(gKeyNew + 0x246) = 0;
            break;
        case 0x408:
            *(short*)(gKeyNew + 0x248) = 0;
            break;
        case 0x409:
            *(short*)(gKeyNew + 0x232) = 0;
            break;
        case 0x40a:
            *(short*)(gKeyNew + 0x24a) = 0;
            break;
        case 0x40b:
            *(short*)(gKeyNew + 0x24c) = 0;
            break;
        case 0x40c:
            *(short*)(gKeyNew + 0x24e) = 0;
            break;
        case 0x40d:
            *(short*)(gKeyNew + 0x250) = 0;
            break;
        case 0x40e:
            *(short*)(gKeyNew + 0x252) = 0;
            break;
        case 0x40f:
            *(short*)(gKeyNew + 0x23c) = 0;
            break;
        case 0x410:
            *(short*)(gKeyNew + 0x22e) = 0;
            break;
        case 0x411:
            *(short*)(gKeyNew + 0x230) = 0;
            break;
        case 0x412:
            *(short*)(gKeyNew + 0x254) = 0;
            break;
        case 0x413:
            *(short*)(gKeyNew + 0x256) = 0;
            break;
        case 0x414:
            *(short*)(gKeyNew + 0x258) = 0;
            break;
        case 0x415:
            *(short*)(gKeyNew + 0x25a) = 0;
            break;
        case 0x416:
            *(short*)(gKeyNew + 0x25c) = 0;
            break;
        case 0x417:
            *(short*)(gKeyNew + 0x25e) = 0;
            break;
        case 0x418:
            *(short*)(gKeyNew + 0x260) = 0;
            break;
        case 0x419:
            *(short*)(gKeyNew + 0x262) = 0;
            break;
        case 0x41a:
            *(short*)(gKeyNew + 0x264) = 0;
            break;
        case 0x41b:
            *(short*)(gKeyNew + 0x266) = 0;
            break;
        case 0x41c:
            *(short*)(gKeyNew + 0x268) = 0;
            break;
        case 0x41d:
            *(short*)(gKeyNew + 0x26a) = 0;
            break;
        case 0x41e:
            *(short*)(gKeyNew + 0x26c) = 0;
            break;
        case 0x41f:
            *(short*)(gKeyNew + 0x26e) = 0;
            break;
        default:
            if (key < 0xff)
                *(short*)(gKeyNew + 0x18 + key * 2) = 0;
            break;
    }
    if (g_c007a0) {
        if (key == 0x44) {
            *(short*)((char*)(char*)pad1 + 0x78) = 0;
            return 1;
        }
        if (key == 0x41) {
            *(short*)((char*)(char*)pad1 + 0x78) = 0;
            return 1;
        }
        if (key == 0x57) {
            *(short*)((char*)(char*)pad1 + 0x7a) = 0;
            return 1;
        }
        if (key == 0x53) {
            *(short*)((char*)(char*)pad1 + 0x7a) = 0;
            return 1;
        }
        if (key == 0x4a) {
            *(short*)((char*)(char*)pad1 + 0x7c) = 0;
            return 1;
        }
        if (key == 0x47) {
            *(short*)((char*)(char*)pad1 + 0x7c) = 0;
            return 1;
        }
        if (key == 0x59) {
            *(short*)((char*)(char*)pad1 + 0x7e) = 0;
            return 1;
        }
        if (key == 0x48) {
            *(short*)((char*)(char*)pad1 + 0x7e) = 0;
            return 1;
        }
        if (key == 0x5a) {
            *(short*)((char*)(char*)pad1 + 0x80) = 0;
            return 1;
        }
        if (key == 0x58) {
            *(short*)((char*)(char*)pad1 + 0x82) = 0;
            return 1;
        }
        if (key == 0x43) {
            *(short*)((char*)(char*)pad1 + 0x84) = 0;
            return 1;
        }
        if (key == 0x56) {
            *(short*)((char*)(char*)pad1 + 0x86) = 0;
            return 1;
        }
        if (key == 0x4f) {
            *(short*)((char*)(char*)pad1 + 0x88) = 0;
            return 1;
        }
        if (key == 0x4c) {
            *(short*)((char*)(char*)pad1 + 0x8a) = 0;
            return 1;
        }
        if (key == 0x4b) {
            *(short*)((char*)(char*)pad1 + 0x8c) = 0;
            return 1;
        }
        if (key == 0x3b) {
            *(short*)((char*)(char*)pad1 + 0x8e) = 0;
            return 1;
        }
        if (key == 0x42) {
            *(short*)((char*)(char*)pad1 + 0x90) = 0;
            return 1;
        }
        if (key == 0x4e) {
            *(short*)((char*)(char*)pad1 + 0x92) = 0;
            return 1;
        }
        if (key == 0x4d) {
            *(short*)((char*)(char*)pad1 + 0x94) = 0;
            return 1;
        }
        if (key == 0x2c) {
            *(short*)((char*)(char*)pad1 + 0x96) = 0;
            return 1;
        }
        if (key == 0x2e) {
            *(short*)((char*)(char*)pad1 + 0x98) = 0;
            return 1;
        }
        if (key == 0x2f) {
            *(short*)((char*)(char*)pad1 + 0x9a) = 0;
            return 1;
        }
        if (key == 0x417) {
            *(short*)((char*)(char*)pad1 + 0x9c) = 0;
            return 1;
        }
        if (key == 0x41a) {
            *(short*)((char*)(char*)pad1 + 0x9e) = 0;
            return 1;
        }
    }
    return 1;
}
