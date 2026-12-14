#include "Pad.h"
#include "Placeable.h"
#include "Vector.h"
#include <windows.h>
#include <mmsystem.h>
#include <ddraw.h>
#include <dsound.h>
#include <d3d9.h>
#include "Pool.h"
#include "KeyboardState.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <math.h>
CKeyboardState gTempKeyState; // 0xc00050

// Unit 0x7773a0-0x777f30 (split from Entity/Vehicle/VehicleRender.cpp; start: low objmap boundary, behaviour agrees): keyboard.
extern char gDebugKeyboardPad;       // 0xc007a0: debug pad on the keyboard

// keyboard down event: sets the key's word in the new keyboard state 0xc00050 (F keys at +0,
// characters at +0x18, the rest by the table); with the debug flag 0xc007a0, keys also drive pad 2.
// 0x7773a0
int KeyboardDown_7773a0(int* event) {
    CPad::GetPad(0);
    CPad* pad1 = CPad::GetPad(1);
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
            gTempKeyState.fKeys[key - 0x3e9] = 255;
            break;
        case 0x3e8:
            gTempKeyState.extended[0] = 255;
            break;
        case 0x3f5:
            gTempKeyState.extended[1] = 255;
            break;
        case 0x3f6:
            gTempKeyState.extended[2] = 255;
            break;
        case 0x3f7:
            gTempKeyState.extended[3] = 255;
            break;
        case 0x3f8:
            gTempKeyState.extended[4] = 255;
            break;
        case 0x3f9:
            gTempKeyState.extended[5] = 255;
            break;
        case 0x3fa:
            gTempKeyState.extended[6] = 255;
            break;
        case 0x3fb:
            gTempKeyState.extended[7] = 255;
            break;
        case 0x3fc:
            gTempKeyState.extended[8] = 255;
            break;
        case 0x3fd:
            gTempKeyState.extended[9] = 255;
            break;
        case 0x3fe:
            gTempKeyState.extended[10] = 255;
            break;
        case 0x3ff:
            gTempKeyState.extended[14] = 255;
            break;
        case 0x400:
            gTempKeyState.extended[15] = 255;
            break;
        case 0x401:
            gTempKeyState.extended[17] = 255;
            break;
        case 0x402:
            gTempKeyState.extended[16] = 255;
            break;
        case 0x403:
            gTempKeyState.extended[19] = 255;
            break;
        case 0x404:
            gTempKeyState.extended[20] = 255;
            break;
        case 0x405:
            gTempKeyState.extended[21] = 255;
            break;
        case 0x406:
            gTempKeyState.extended[22] = 255;
            break;
        case 0x407:
            gTempKeyState.extended[23] = 255;
            break;
        case 0x408:
            gTempKeyState.extended[24] = 255;
            break;
        case 0x409:
            gTempKeyState.extended[13] = 255;
            break;
        case 0x40a:
            gTempKeyState.extended[25] = 255;
            break;
        case 0x40b:
            gTempKeyState.extended[26] = 255;
            break;
        case 0x40c:
            gTempKeyState.extended[27] = 255;
            break;
        case 0x40d:
            gTempKeyState.extended[28] = 255;
            break;
        case 0x40e:
            gTempKeyState.extended[29] = 255;
            break;
        case 0x40f:
            gTempKeyState.extended[18] = 255;
            break;
        case 0x410:
            gTempKeyState.extended[11] = 255;
            break;
        case 0x411:
            gTempKeyState.extended[12] = 255;
            break;
        case 0x412:
            gTempKeyState.extended[30] = 255;
            break;
        case 0x413:
            gTempKeyState.extended[31] = 255;
            break;
        case 0x414:
            gTempKeyState.extended[32] = 255;
            break;
        case 0x415:
            gTempKeyState.extended[33] = 255;
            break;
        case 0x416:
            gTempKeyState.extended[34] = 255;
            break;
        case 0x417:
            gTempKeyState.extended[35] = 255;
            break;
        case 0x418:
            gTempKeyState.extended[36] = 255;
            break;
        case 0x419:
            gTempKeyState.extended[37] = 255;
            break;
        case 0x41a:
            gTempKeyState.extended[38] = 255;
            break;
        case 0x41b:
            gTempKeyState.extended[39] = 255;
            break;
        case 0x41c:
            gTempKeyState.extended[40] = 255;
            break;
        case 0x41d:
            gTempKeyState.extended[41] = 255;
            break;
        case 0x41e:
            gTempKeyState.extended[42] = 255;
            break;
        case 0x41f:
            gTempKeyState.extended[43] = 255;
            break;
        default:
            if (key < 0xff)
                gTempKeyState.standardKeys[key] = 255;
            break;
    }
    if (gDebugKeyboardPad) {
        if (key == 0x44) {
            pad1->PCTempKeyState.w[0] = 128;
            return 1;
        }
        if (key == 0x41) {
            pad1->PCTempKeyState.w[0] = -128;
            return 1;
        }
        if (key == 0x57) {
            pad1->PCTempKeyState.w[1] = 128;
            return 1;
        }
        if (key == 0x53) {
            pad1->PCTempKeyState.w[1] = -128;
            return 1;
        }
        if (key == 0x4a) {
            pad1->PCTempKeyState.w[2] = 128;
            return 1;
        }
        if (key == 0x47) {
            pad1->PCTempKeyState.w[2] = -128;
            return 1;
        }
        if (key == 0x59) {
            pad1->PCTempKeyState.w[3] = 128;
            return 1;
        }
        if (key == 0x48) {
            pad1->PCTempKeyState.w[3] = -128;
            return 1;
        }
        if (key == 0x5a) {
            pad1->PCTempKeyState.w[4] = 255;
            return 1;
        }
        if (key == 0x58) {
            pad1->PCTempKeyState.w[5] = 255;
            return 1;
        }
        if (key == 0x43) {
            pad1->PCTempKeyState.w[6] = 255;
            return 1;
        }
        if (key == 0x56) {
            pad1->PCTempKeyState.w[7] = 255;
            return 1;
        }
        if (key == 0x4f) {
            pad1->PCTempKeyState.w[8] = 255;
            return 1;
        }
        if (key == 0x4c) {
            pad1->PCTempKeyState.w[9] = 255;
            return 1;
        }
        if (key == 0x4b) {
            pad1->PCTempKeyState.w[10] = 255;
            return 1;
        }
        if (key == 0x3b) {
            pad1->PCTempKeyState.w[11] = 255;
            return 1;
        }
        if (key == 0x42) {
            pad1->PCTempKeyState.w[12] = 255;
            return 1;
        }
        if (key == 0x4e) {
            pad1->PCTempKeyState.w[13] = 255;
            return 1;
        }
        if (key == 0x4d) {
            pad1->PCTempKeyState.w[14] = 255;
            return 1;
        }
        if (key == 0x2c) {
            pad1->PCTempKeyState.w[15] = 255;
            return 1;
        }
        if (key == 0x2e) {
            pad1->PCTempKeyState.w[16] = 255;
            return 1;
        }
        if (key == 0x2f) {
            pad1->PCTempKeyState.w[17] = 255;
            return 1;
        }
        if (key == 0x417) {
            pad1->PCTempKeyState.w[18] = 255;
            return 1;
        }
        if (key == 0x41a) {
            pad1->PCTempKeyState.w[19] = 255;
            return 1;
        }
    }
    return 1;
}

// keyboard up event: sets the key's word in the new keyboard state 0xc00050 (F keys at +0,
// characters at +0x18, the rest by the table); with the debug flag 0xc007a0, keys also drive pad 2.
// 0x7779e0
int KeyboardUp_7779e0(int* event) {
    CPad::GetPad(0);
    CPad* pad1 = CPad::GetPad(1);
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
            gTempKeyState.fKeys[key - 0x3e9] = 0;
            break;
        case 0x3e8:
            gTempKeyState.extended[0] = 0;
            break;
        case 0x3f5:
            gTempKeyState.extended[1] = 0;
            break;
        case 0x3f6:
            gTempKeyState.extended[2] = 0;
            break;
        case 0x3f7:
            gTempKeyState.extended[3] = 0;
            break;
        case 0x3f8:
            gTempKeyState.extended[4] = 0;
            break;
        case 0x3f9:
            gTempKeyState.extended[5] = 0;
            break;
        case 0x3fa:
            gTempKeyState.extended[6] = 0;
            break;
        case 0x3fb:
            gTempKeyState.extended[7] = 0;
            break;
        case 0x3fc:
            gTempKeyState.extended[8] = 0;
            break;
        case 0x3fd:
            gTempKeyState.extended[9] = 0;
            break;
        case 0x3fe:
            gTempKeyState.extended[10] = 0;
            break;
        case 0x3ff:
            gTempKeyState.extended[14] = 0;
            break;
        case 0x400:
            gTempKeyState.extended[15] = 0;
            break;
        case 0x401:
            gTempKeyState.extended[17] = 0;
            break;
        case 0x402:
            gTempKeyState.extended[16] = 0;
            break;
        case 0x403:
            gTempKeyState.extended[19] = 0;
            break;
        case 0x404:
            gTempKeyState.extended[20] = 0;
            break;
        case 0x405:
            gTempKeyState.extended[21] = 0;
            break;
        case 0x406:
            gTempKeyState.extended[22] = 0;
            break;
        case 0x407:
            gTempKeyState.extended[23] = 0;
            break;
        case 0x408:
            gTempKeyState.extended[24] = 0;
            break;
        case 0x409:
            gTempKeyState.extended[13] = 0;
            break;
        case 0x40a:
            gTempKeyState.extended[25] = 0;
            break;
        case 0x40b:
            gTempKeyState.extended[26] = 0;
            break;
        case 0x40c:
            gTempKeyState.extended[27] = 0;
            break;
        case 0x40d:
            gTempKeyState.extended[28] = 0;
            break;
        case 0x40e:
            gTempKeyState.extended[29] = 0;
            break;
        case 0x40f:
            gTempKeyState.extended[18] = 0;
            break;
        case 0x410:
            gTempKeyState.extended[11] = 0;
            break;
        case 0x411:
            gTempKeyState.extended[12] = 0;
            break;
        case 0x412:
            gTempKeyState.extended[30] = 0;
            break;
        case 0x413:
            gTempKeyState.extended[31] = 0;
            break;
        case 0x414:
            gTempKeyState.extended[32] = 0;
            break;
        case 0x415:
            gTempKeyState.extended[33] = 0;
            break;
        case 0x416:
            gTempKeyState.extended[34] = 0;
            break;
        case 0x417:
            gTempKeyState.extended[35] = 0;
            break;
        case 0x418:
            gTempKeyState.extended[36] = 0;
            break;
        case 0x419:
            gTempKeyState.extended[37] = 0;
            break;
        case 0x41a:
            gTempKeyState.extended[38] = 0;
            break;
        case 0x41b:
            gTempKeyState.extended[39] = 0;
            break;
        case 0x41c:
            gTempKeyState.extended[40] = 0;
            break;
        case 0x41d:
            gTempKeyState.extended[41] = 0;
            break;
        case 0x41e:
            gTempKeyState.extended[42] = 0;
            break;
        case 0x41f:
            gTempKeyState.extended[43] = 0;
            break;
        default:
            if (key < 0xff)
                gTempKeyState.standardKeys[key] = 0;
            break;
    }
    if (gDebugKeyboardPad) {
        if (key == 0x44) {
            pad1->PCTempKeyState.w[0] = 0;
            return 1;
        }
        if (key == 0x41) {
            pad1->PCTempKeyState.w[0] = 0;
            return 1;
        }
        if (key == 0x57) {
            pad1->PCTempKeyState.w[1] = 0;
            return 1;
        }
        if (key == 0x53) {
            pad1->PCTempKeyState.w[1] = 0;
            return 1;
        }
        if (key == 0x4a) {
            pad1->PCTempKeyState.w[2] = 0;
            return 1;
        }
        if (key == 0x47) {
            pad1->PCTempKeyState.w[2] = 0;
            return 1;
        }
        if (key == 0x59) {
            pad1->PCTempKeyState.w[3] = 0;
            return 1;
        }
        if (key == 0x48) {
            pad1->PCTempKeyState.w[3] = 0;
            return 1;
        }
        if (key == 0x5a) {
            pad1->PCTempKeyState.w[4] = 0;
            return 1;
        }
        if (key == 0x58) {
            pad1->PCTempKeyState.w[5] = 0;
            return 1;
        }
        if (key == 0x43) {
            pad1->PCTempKeyState.w[6] = 0;
            return 1;
        }
        if (key == 0x56) {
            pad1->PCTempKeyState.w[7] = 0;
            return 1;
        }
        if (key == 0x4f) {
            pad1->PCTempKeyState.w[8] = 0;
            return 1;
        }
        if (key == 0x4c) {
            pad1->PCTempKeyState.w[9] = 0;
            return 1;
        }
        if (key == 0x4b) {
            pad1->PCTempKeyState.w[10] = 0;
            return 1;
        }
        if (key == 0x3b) {
            pad1->PCTempKeyState.w[11] = 0;
            return 1;
        }
        if (key == 0x42) {
            pad1->PCTempKeyState.w[12] = 0;
            return 1;
        }
        if (key == 0x4e) {
            pad1->PCTempKeyState.w[13] = 0;
            return 1;
        }
        if (key == 0x4d) {
            pad1->PCTempKeyState.w[14] = 0;
            return 1;
        }
        if (key == 0x2c) {
            pad1->PCTempKeyState.w[15] = 0;
            return 1;
        }
        if (key == 0x2e) {
            pad1->PCTempKeyState.w[16] = 0;
            return 1;
        }
        if (key == 0x2f) {
            pad1->PCTempKeyState.w[17] = 0;
            return 1;
        }
        if (key == 0x417) {
            pad1->PCTempKeyState.w[18] = 0;
            return 1;
        }
        if (key == 0x41a) {
            pad1->PCTempKeyState.w[19] = 0;
            return 1;
        }
    }
    return 1;
}
