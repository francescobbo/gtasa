#pragma once
#include "AnimBlendAssoc.h"
#include "AnimManager.h"
// Placeholder classes (owner unknown) whose members the task units call; names are addresses.
// One declaration per class, unified from the per-unit declarations of the bulk lifters
// (tools/lowhang). Members are only what matched code proves; slot names: see the base headers.

// An animation callback as the exe stores it (CAnimBlendAssociation +0x34): called with the association and the data pointer.
typedef void (*AnimCallback)(CAnimBlendAssociation*, void*);
CAnimBlendAssociation* GetAssociation(RwObject* clump, int id);                      // 0x4e07c0 the clump's anim by id
