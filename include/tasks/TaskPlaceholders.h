#pragma once
#include "AnimBlendAssoc.h"
// Placeholder classes (owner unknown) whose members the task units call; names are addresses.
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.

// An animation callback as the exe stores it (CAnimBlendAssociation +0x34): called with the association and the data pointer.
typedef void (*AnimCallback)(CAnimBlendAssociation*, void*);
// CAnimBlendAssociation::hier points to a CAnimHier_4da (src/unit_4d9422.cpp, not yet in a header): its +0x10 is the
// clip length (totalLength). Only that member is read by the tasks, through this view.
struct CAnimHierLength_4da {
    char pad_0[0x10];
    float totalLength; // +0x10
};
CAnimBlendAssociation* Func_4de870(void* clump, int group, int id, float delta); // 0x4de870 blend in an anim
CAnimBlendAssociation* Func_4e07c0(void* clump, int id);                         // 0x4e07c0 the clump's anim by id
