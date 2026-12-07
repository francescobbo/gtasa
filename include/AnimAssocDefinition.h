#pragma once
// Animation group definitions (ANIMGRP.DAT, 0x91 slots at 0x91a640, 0xbc6120 in use). Names and layout
// from gta-reversed (AnimAssocDefinition, AnimDescriptor); checked against CAnimManager::AddAnimAssocDefinition
// (0x4ddd20), AddAnimToAssocDefinition (0x4dde00) and CreateAnimAssocGroups (0x4dde40).
struct AnimDescriptor {
    int AnimId; // +0x0
    int Flags;  // +0x4
};
typedef char AnimDescriptor_size_check[sizeof(AnimDescriptor) == 0x8 || sizeof(void*) != 4 ? 1 : -1];

struct AnimAssocDefinition {
    char GroupName[0x10];       // +0x0
    char BlockName[0x10];       // +0x10
    int ModelIndex;             // +0x20 -1 when the group has no model
    int NumAnims;               // +0x24
    char** AnimNames;           // +0x28 NumAnims pointers to 0x18-byte strings (gta-reversed: const char**)
    AnimDescriptor* AnimDescr;  // +0x2c
};
typedef char AnimAssocDefinition_size_check[sizeof(AnimAssocDefinition) == 0x30 || sizeof(void*) != 4 ? 1 : -1];
extern AnimAssocDefinition gAnimAssocDefinitions[0x91]; // 0x91a640 keep extern: 145 entries of 6 values each (over 200 values)
