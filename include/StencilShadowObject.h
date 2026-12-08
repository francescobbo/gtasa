#pragma once
// CStencilShadowObject: a stencil-shadow record (64 of them, gStencilShadowObjects at 0xd0bbb8; the lists
// 0xd0bba4 in use / 0xd0bba0 free). Class and global name from gta-reversed's CStencilShadowObject /
// CStencilShadows::m_StencilShadowObjects (same size, same fields: owner, face count, type, links; the fields
// keep the names the code in src/World/Weather.cpp gave them: id = m_pOwner, numTris = m_NumShadowFaces,
// kind = m_Type, f8 = m_FaceID, fc = m_SizeOfShadowFacesData, data = m_ShadowFacesData).
// entity +0 (referenced), triangle count +4, kind +6 (1 vehicle, 2 object/other), +8 = 9 * triangles, +0xc,
// edge / vertex data +0x10 (0x6c per triangle), links next +0x14 / prev +0x18.
class CEntity;
struct CVector;
struct CStencilShadowObject {
    CStencilShadowObject();  // 0x7586c0 empty
    ~CStencilShadowObject(); // 0x7586d0 empty
    CEntity* id;   // +0x0 the entity (referenced)
    short numTris; // +0x4
    char kind;     // +0x6
    char pad_7;
    int f8;             // +0x8
    int fc;             // +0xc
    CVector* data;      // +0x10 the shadow face vertices: 9 per triangle (0x6c bytes), CVector-sized
    CStencilShadowObject* next; // +0x14
    CStencilShadowObject* prev; // +0x18
    void Release();
    CStencilShadowObject* Init_759f90(CEntity* id, unsigned char kind); // 0x759f90
};
typedef char CStencilShadowObject_size_check[sizeof(CStencilShadowObject) == 0x1c || sizeof(void*) != 4 ? 1 : -1];
extern CStencilShadowObject gStencilShadowObjects[64]; // 0xd0bbb8
