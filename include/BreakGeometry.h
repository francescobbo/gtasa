#pragma once
// The breakable plugin's data of a clump / atomic (RenderWare plugin 0x253f2fd, 4 bytes in the object: a pointer to this).
// BreakableRead (0x5b39c0) reads it as a 0x34-byte header and the arrays after it in one block; the writer 0x5b38e0
// writes the same arrays. Field names after gta-reversed's tBreakGeometry (by role: counts, positions, uvs, colours,
// faces, materials), checked against the sizes BreakableRead gives each array.
struct CBreakGeometry {
    int field_0;                       // +0x0 tested by CBreakObject::Func_5b5660 (0: ground point from the matrix)
    unsigned short m_nNumVertices;     // +0x4
    short field_6;                     // +0x6
    float* m_pVertexPos;               // +0x8 numVertices * 0xc
    float* m_pTexCoors;                // +0xc numVertices * 8
    unsigned char* m_pVertColors;      // +0x10 numVertices * 4 (rgba)
    unsigned short m_nNumFaces;        // +0x14
    short field_16;                    // +0x16
    unsigned short* m_pFaces;          // +0x18 numFaces * 6 (three vertex indices)
    unsigned short* m_pFaceMaterials;  // +0x1c numFaces * 2 (material id of each face)
    unsigned short m_nNumMaterials;    // +0x20
    short field_22;                    // +0x22
    void** m_pTextures;                // +0x24 numMaterials textures (RwTexture*, read per name by BreakableRead)
    char* m_pTextureNames;             // +0x28 numMaterials * 0x20
    char* m_pMaskNames;                // +0x2c numMaterials * 0x20
    float* m_pMaterialColors;          // +0x30 numMaterials * 0xc
};
typedef char CBreakGeometry_size_check[sizeof(CBreakGeometry) == 0x34 || sizeof(void*) != 4 ? 1 : -1];
