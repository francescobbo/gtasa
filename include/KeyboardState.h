#pragma once
// One keyboard state: 0x138 words (0x270 bytes), one word per key, non-zero = down (the event handlers store 255).
// The layout is what the code proves: a loop over 12 function keys at +0, a loop over 255 character keys from
// +0x18 (a character code indexes it directly), then 44 words from +0x218 that the key-event switch assigns by
// RenderWare key code (0x3e8 -> +0x218, 0x3f5 -> +0x21a, ...); the names of those 44 keys are not proved.
// Class name and the temp/new/old roles from gta-reversed (CKeyboardState; CPad::TempKeyState/NewKeyState/OldKeyState),
// roles confirmed by the copies in 0x552df0's update (old = new; new = temp).
class CKeyboardState {
public:
    __declspec(noinline) void Clear(); // 0x54fbe0 (leaves the word at +0x23c)
    short fKeys[12];         // +0x0
    short standardKeys[256]; // +0x18 (0xff used)
    short extended[44];      // +0x218
};
typedef char CKeyboardState_size_check[sizeof(CKeyboardState) == 0x270 || sizeof(void*) != 4 ? 1 : -1];

extern CKeyboardState gTempKeyState; // 0xc00050 written by the key events
extern CKeyboardState gOldKeyState;  // 0xc002c0 previous frame
extern CKeyboardState gNewKeyState;  // 0xc00530 this frame
