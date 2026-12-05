#pragma once
#include "AnimBlendAssoc.h"
// Placeholder classes (owner unknown) whose members the task units call; names are addresses.
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.

// An animation callback as the exe stores it (CAnimBlendAssociation +0x34): called with the association and the data pointer.
typedef void (*AnimCallback)(CAnimBlendAssociation*, void*);
CAnimBlendAssociation* Func_4de870(void* clump, int group, int id, float delta); // 0x4de870 blend in an anim
CAnimBlendAssociation* Func_4e07c0(void* clump, int id);                         // 0x4e07c0 the clump's anim by id
