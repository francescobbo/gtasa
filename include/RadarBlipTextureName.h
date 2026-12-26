#pragma once
// One entry of the radar blip sprite table at 0x943158 (64 entries): the texture name in the "hud"
// dictionary and its mask name (name ours, from behaviour: LoadRadarTextures 0x59f8b0 uses .name).
struct RadarBlipTextureName {
    const char* name; // +0x0
    const char* mask; // +0x4
};
