// GTA_PORT side of include/RpGeometry.h: RpGeometry as rw::Geometry; the mesh, morph target and material list
// records keep the game's structs (librw's layout).
#pragma once
#include "rwport_base.h"

RWP_SAME_LAYOUT(RpMesh, rw::Mesh);
RWP_SAME_OFFSET(RpMesh, material, rw::Mesh, material);
static_assert(offsetof(RpMeshHeader, meshes) == sizeof(rw::MeshHeader), "RpMeshHeader: meshes follow the header");
RWP_SAME_LAYOUT(RpMorphTarget, rw::MorphTarget);
RWP_SAME_OFFSET(RpMorphTarget, boundingSphere, rw::MorphTarget, boundingSphere);
RWP_SAME_OFFSET(RpMorphTarget, verts, rw::MorphTarget, vertices);
RWP_SAME_OFFSET(RpMorphTarget, normals, rw::MorphTarget, normals);
RWP_SAME_LAYOUT(RpMaterialList, rw::MaterialList);
RWP_SAME_OFFSET(RpMaterialList, numMaterials, rw::MaterialList, numMaterials);

struct RpGeometry : rw::Geometry {
    RWP_FIELD(unsigned short, lockedSinceLastInst, this->rw::Geometry::lockedSinceInst);
    RWP_FIELD(RpMaterialList, matList, this->rw::Geometry::matList);
    RWP_FIELD(void*, triangles, this->rw::Geometry::triangles);
    RWP_FIELD(void*, preLitLum, this->rw::Geometry::colors);
    RWP_ARRAY(void*, 8, texCoords, this->rw::Geometry::texCoords);
    RWP_FIELD(RpMeshHeader*, mesh, this->rw::Geometry::meshHeader);
    RWP_FIELD(RpMorphTarget*, morphTarget, this->rw::Geometry::morphTargets);
};
