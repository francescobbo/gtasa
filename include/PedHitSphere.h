#pragma once
// name inferred from behaviour (gta-reversed has no name for it): one entry per hit bone of a ped, used to build
// the ped's hit col model (CPedModelInfo::CreateHitColModelSkinned, Models/ModelInfoClasses.cpp). The table is gPedHitSpheres_9162f4[12].
struct PedHitSphere {
    int bone;   // +0x0 hierarchy bone id
    int piece;  // +0x4 body piece
    float x, y, z; // +0x8 offset in the bone
    float radius;  // +0x14
    int pad;       // +0x18
};
typedef char PedHitSphere_size_check[sizeof(PedHitSphere) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
