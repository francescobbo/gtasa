#pragma once
// Declarations of NodeNamePlugin.cpp's functions (frame node-name plugin) that other units call.

const char* GetFrameNodeName(void* frame); // 0x763c00 the frame's node name, 0 without the plugin

// declared for the units that call them (tools/declhome.py --move)
int Func_763b80();  // 0x763b80
