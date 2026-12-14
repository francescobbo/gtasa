#pragma once
// One slot of the script's (model, anim file name) list at 0xabc1c0 (8 slots; model -1 = free).
// Name from behaviour (0x47a000 remembers a model and its anim file name; 0x5ead60 saves and loads the list).
struct CModelAnimEntry {
    int model;      // +0x0
    char name[16];  // +0x4
};                  // 0x14
extern CModelAnimEntry gScriptAttachedAnimGroups[8]; // 0xabc1c0, model -1 free
