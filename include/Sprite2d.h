#pragma once
// CSprite2d: one RenderWare texture pointer (+0x0). The name and the Delete body (destroy the texture, clear
// the pointer) follow gta-reversed's CSprite2d by behaviour only; the address 0x757d70 is also the
// destructor of CStatic_756970 in StaticObjects.h (the same 4-byte sprite type). Copies (not replaced yet):
// CSprite2d_469, CSprite2d_46d (derives CStatic_756970), CSprite2d_59f.
class CSprite2d {
public:
    void* m_pTexture; // +0x0 RwTexture*
    void Delete();    // 0x757d70
};
typedef char CSprite2d_size_check[sizeof(CSprite2d) == 0x4 || sizeof(void*) != 4 ? 1 : -1];
